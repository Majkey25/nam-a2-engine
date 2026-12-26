#include "benchmark.h"
#include "nam_a2_blood.h"
#include "namb_reader.h"

#include <array>
#include <cstdint>
#include <fstream>
#include <iterator>

#ifdef A2_FULL
#define REF(x) nam_a2full_##x
#define BLOOD(x) blood_nam_a2full_##x
constexpr auto checkShape = namb_check_a2full;
constexpr auto model = "A2-Full";
#else
#define REF(x) nam_a2lite_##x
#define BLOOD(x) blood_nam_a2lite_##x
constexpr auto checkShape = namb_check_a2lite;
constexpr auto model = "A2-Lite";
#endif

// Both engines use the same capture and reinitialize the same aligned
// storage. Neither loading weights nor prewarming is in the timed region.
alignas(64) static REF(weights_t) weights;
alignas(64) static REF(state_t) state;
alignas(64) static REF(t) instance;
alignas(64) static std::array<float, 65536> input;
alignas(64) static std::array<float, 64> output;

int main(int argc, char** argv) {
    if (argc != 2)
        return 2;
    std::ifstream file(argv[1], std::ios::binary);
    std::vector<char> bytes(std::istreambuf_iterator<char>(file), {});
    namb_model_t capture{};
    if (namb_parse(bytes.data(), bytes.size(), &capture) != NAMB_OK ||
        namb_verify_crc(bytes.data(), bytes.size()) != NAMB_OK ||
        checkShape(&capture) != NAMB_OK ||
        REF(load_weights)(&weights, capture.weights, static_cast<int>(capture.weight_count))) {
        std::fprintf(stderr, "Cannot load %s as %s\n", argv[1], model);
        return 1;
    }

    std::uint32_t seed = 0x379b7e31;
    for (auto& sample : input) {
        seed = 1664525u * seed + 1013904223u;
        sample = static_cast<float>(seed >> 8) * 0x1p-25f - 0.25f;
    }
    std::printf("%s: %s vs %s, %zu bytes of model state\n",
                model, REF(instruction_set)(), BLOOD(instruction_set)(), sizeof(state));
    const auto initRef = [] {
        REF(init)(&instance, &weights, &state);
        REF(prewarm)(&instance);
    };
    const auto initBlood = [] {
        BLOOD(init)(&instance, &weights, &state);
        BLOOD(prewarm)(&instance);
    };
    for (int frames : {8, 16, 32, 64}) {
        const auto run = [frames](auto process, int i) {
            const float* in = input.data() + (i * frames) % input.size();
            float* out = output.data();
            process(&instance, &in, &out, frames);
            return out[frames - 1];
        };
        bench::compare(model, frames, 48000, initRef, initBlood,
                       [&](int i) { return run(REF(process), i); },
                       [&](int i) { return run(BLOOD(process), i); });
    }
}
