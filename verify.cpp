// Compare CRC verification on a Cortex-M7 in QEMU.
// QEMU counts instructions. It does not model cycles, caches or flash, so this is not a timing.
#include <cstdlib>
#include <cstdio>
#include <cstdint>
#include "namb_reader.h"
extern "C" namb_status_t stock_verify_crc(const void*, size_t);
#include "fixtures.h"

extern "C" {
extern uint32_t __bss_start__, __bss_end__, __stack;
void initialise_monitor_handles(void);
void __libc_init_array(void);
void _init(void) {}
int  main(void);

void Reset_Handler(void)
{
    *(volatile uint32_t*)0xE000ED88 |= 0xFu << 20; // CPACR: FPU on
    __asm volatile("dsb\n isb\n vmsr fpscr, %0" ::"r"(3u << 24)); // FZ and DN, as t3k_pedal.cpp sets them
    for(volatile uint32_t* p = &__bss_start__; p < &__bss_end__; p++)
        *p = 0;
    initialise_monitor_handles();
    __libc_init_array();
    exit(main());
}
void Fault_Handler(void)
{
    static const char msg[] = "FAIL fault\n";
    register int         r0 __asm("r0") = 4; // SYS_WRITE0
    register const char* r1 __asm("r1") = msg;
    __asm volatile("bkpt 0xAB" ::"r"(r0), "r"(r1) : "memory");
    exit(1);
}
__attribute__((section(".isr_vector"), used)) void* const vectors[16]
    = {&__stack, (void*)Reset_Handler, (void*)Fault_Handler, (void*)Fault_Handler, (void*)Fault_Handler,
       (void*)Fault_Handler, (void*)Fault_Handler};
}

#define SYST_CSR (*(volatile uint32_t*)0xE000E010)
#define SYST_RVR (*(volatile uint32_t*)0xE000E014)
#define SYST_CVR (*(volatile uint32_t*)0xE000E018)

template <typename F>
static uint32_t Ticks(F&& f)
{
    SYST_RVR = 0xFFFFFF;
    SYST_CVR = 0;
    SYST_CSR = 5;
    __asm volatile("dsb\n isb");
    const uint32_t start = SYST_CVR;
    f();
    const uint32_t end = SYST_CVR;
    return (start - end) & 0xFFFFFF;
}


static volatile int sink;
alignas(4) static unsigned char scratch[49081];
int main() {
    unsigned loops = 2000000;
    const auto cal = Ticks([&]{
        __asm volatile("1: subs %0, #1\n bne 1b" : "+r"(loops)::"cc");
    });
    if (!cal) return 1;
    const unsigned scale = 4000000u/cal;
    printf("CALIBRATION %u\n", scale);
    unsigned count = 0;
    for (const auto& fixture : examples) {
        const unsigned n = fixture.size;
        if (n < 32 || n >= sizeof(scratch)) return 2;
        for (unsigned i=0;i<n;++i) scratch[i+1] = fixture.data[i];
        auto* p = scratch + 1;
        const auto a = Ticks([&]{sink=stock_verify_crc(p,n);});
        if (sink!=NAMB_OK) return 3;
        const auto b = Ticks([&]{sink=namb_verify_crc(p,n);});
        if (sink!=NAMB_OK) return 4;
        printf("CRC bytes=%u original=%u table=%u file=%u\n", n,
               static_cast<unsigned>(a*scale), static_cast<unsigned>(b*scale), count);
        for(unsigned i=0;i<64;i++){
            const unsigned pos = (i*787+28)%n;
            p[pos]^=1;
            const auto code = stock_verify_crc(p,n);
            if(code==NAMB_OK||code!=namb_verify_crc(p,n))return 5;
            p[pos]^=1;
        }
        if (namb_verify_crc(p,n-1)!=NAMB_ERR_TRUNCATED) return 6;
        ++count;
    }
    if (count!=16) return 7;
    puts("CRC PASS");
    return 0;
}
