/* Included once per channel count by nam_a2_blood.h. */
#define A2_JOIN_IMPL(a, b) a##b
#define A2_JOIN(a, b) A2_JOIN_IMPL(a, b)
#define A2_REF(suffix) A2_JOIN(A2_BLOOD_MODEL, suffix)
#define A2_ALT(suffix) A2_JOIN(blood_, A2_REF(suffix))
#define A2_COUNT(a) (sizeof(a) / sizeof((a)[0]))

/* Keep these declarations in sync with blood build --emit-header. */
typedef char A2_ALT(_weight_layout)[sizeof(A2_REF(_weights_t)) == A2_BLOOD_WEIGHTS * sizeof(float) ? 1 : -1];
extern int32_t A2_BLOOD_EXPORT(const A2_REF(_weights_t)* w, const float* x, size_t x_len, float* y, size_t y_len,
                               float* rings, size_t rings_len, float* head, size_t head_len,
                               int32_t* cursors, size_t cursors_len, int32_t pos, uint64_t n);

static inline void A2_ALT(_run)(A2_REF(_t)* inst, const float* in, float* out, int n)
{
    A2_REF(_state_t)* s = inst->state;
    /* Disjoint, padded buffers also allow the host to process in place. */
    memcpy(inst->input, in, (size_t)n * sizeof(float));
    memset(inst->input + n, 0, A2_SIMD_PAD * sizeof(float));
    const int32_t pos = A2_BLOOD_EXPORT(
        inst->weights, inst->input, A2_COUNT(inst->input), inst->output, A2_COUNT(inst->output),
        s->rings, A2_COUNT(s->rings), s->head_ring, A2_COUNT(s->head_ring), s->write_pos,
        A2_COUNT(s->write_pos), s->head_write_pos, (uint64_t)n);
    /* A trap returns zero. Never benchmark stale output as a successful block. */
    if (!pos)
        abort();
    s->head_write_pos = pos;
    memcpy(out, inst->output, (size_t)n * sizeof(float));
}

static inline void A2_ALT(_init)(A2_REF(_t)* inst, const A2_REF(_weights_t)* w, A2_REF(_state_t)* state)
{
    A2_REF(_init)(inst, w, state);
    inst->run = A2_ALT(_run);
}

static inline void A2_ALT(_process)(A2_REF(_t)* inst, const float* const* input, float* const* output, int n)
{
    A2_REF(_process)(inst, input, output, n);
}

static inline int A2_ALT(_load_weights)(A2_REF(_weights_t)* dst, const float* weights, int count)
{
    return A2_REF(_load_weights)(dst, weights, count);
}

static inline void A2_ALT(_set_weights)(A2_REF(_t)* inst, const A2_REF(_weights_t)* w)
{
    A2_REF(_set_weights)(inst, w);
}

static inline void A2_ALT(_reset)(A2_REF(_t)* inst) { A2_REF(_reset)(inst); }
static inline void A2_ALT(_prewarm)(A2_REF(_t)* inst) { A2_REF(_prewarm)(inst); }
static inline float A2_ALT(_prewarm_constant)(A2_REF(_t)* inst, float x) { return A2_REF(_prewarm_constant)(inst, x); }
static inline const char* A2_ALT(_instruction_set)(void) { return "Blood f32x8 FMA"; }

#undef A2_COUNT
#undef A2_ALT
#undef A2_REF
#undef A2_JOIN
#undef A2_JOIN_IMPL
#undef A2_BLOOD_MODEL
#undef A2_BLOOD_EXPORT
#undef A2_BLOOD_WEIGHTS
