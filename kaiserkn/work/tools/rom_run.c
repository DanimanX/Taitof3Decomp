/* rom_run PART PARTS [NAME]: runs the ROM itself (Musashi, 68EC020) from the plain `pre` state of every pair of every registered
 * capture (fn_auto.inc) and compares its end with the end of the C translation. No source comment is involved.
 * Conditions are those of tests/test_fn.c: same ports image, same EEPROM, pairs that cross a frame skipped as the test does.
 * Output: E lines (one per entry: pairs, equal, frame, undec, differ, limit, cap | first reason) and A lines (address, first entry). */
#define main tf_main
#include "../../../tests/test_fn.c"
#undef main
#include <setjmp.h>
#include <signal.h>
#include <sys/time.h>
#include "m68k.h"
static const f3mem_t *MM;
unsigned m68k_read_memory_8(unsigned a)
{
    /* with the EEPROM model attached rd8 gives only its DO bit here: take the start / service inputs of the other bits from the port image */
    if (a == 0x4A0001u && MM->eeprom) { f3mem_t p = *MM; p.eeprom = 0; return (rd8(&p, a) & 0xFEu) | (rd8(MM, a) & 1u); }
    return rd8(MM, a);
}
unsigned m68k_read_memory_16(unsigned a) { return rd16(MM, a); }
unsigned m68k_read_memory_32(unsigned a) { return rd32(MM, a); }
/* outputs at 0x4A0000 (watchdog, EEPROM pins) do not change what the inputs read */
static uint8_t img[F3_MMIO_PORTS_SIZE]; static const uint8_t *img0;
static void io(unsigned a, unsigned n) { if (img0 && a + n > 0x4A0000u && a < 0x4A0000u + F3_MMIO_PORTS_SIZE) memcpy(img, img0, sizeof img); }
void m68k_write_memory_8(unsigned a, unsigned v) { wr8(MM, a, (uint8_t)v); io(a, 1); }
void m68k_write_memory_16(unsigned a, unsigned v) { wr16(MM, a, (uint16_t)v); io(a, 2); }
void m68k_write_memory_32(unsigned a, unsigned v) { wr32(MM, a, v); io(a, 4); }
unsigned m68k_read_disassembler_16(unsigned a) { return rd16(MM, a); }
unsigned m68k_read_disassembler_32(unsigned a) { return rd32(MM, a); }
static sigjmp_buf jb;
static void onsig(int s) { siglongjmp(jb, s); }
static void arm(int ms) {   /* CPU time: the result must not depend on the load of the machine */
    struct itimerval t = {{0, 0}, {ms / 1000, (ms % 1000) * 1000}}; setitimer(ITIMER_VIRTUAL, &t, 0); }
enum { NB = 5 };
static const size_t SZ[NB] = { F3_WRAM_SIZE, F3_GFX_SIZE, F3_SPR_SIZE, F3_DPRAM_SIZE, F3_PAL_SIZE };
static uint8_t *P[NB], *A[NB], *B[NB]; static int have[NB];
static uint8_t cur[0x100000]; static uint32_t tl[400000]; static int tn;
static uint16_t first[0x100000];                    /* 1 + entry that ran the word first */
static uint32_t limit_ins = 20000000;
static uint32_t stlo, sthi;                         /* stack area the test does not compare */
static int same_mem(void)
{
    uint32_t lo = stlo - F3_WRAM_BASE, hi = sthi - F3_WRAM_BASE;
    if (lo < hi && hi <= F3_WRAM_SIZE) {
        if (memcmp(A[0], B[0], lo) || memcmp(A[0] + hi, B[0] + hi, F3_WRAM_SIZE - hi)) return 0;
    } else if (memcmp(A[0], B[0], F3_WRAM_SIZE)) return 0;
    for (int k = 1; k < NB; k++) if (have[k] && memcmp(A[k], B[k], SZ[k])) return 0;
    return 1;
}
static const reg_check_t *chk;
static int same_regs(const f3regs_t *w)
{
    for (int k = 0; k <= CR_SR && chk[k].mask; k++) {
        int x = chk[k].reg; uint32_t g, c;
        if (x == CR_PC || x == CR_SR) continue;
        g = m68k_get_reg(0, x < CR_A0 ? (m68k_register_t)(M68K_REG_D0 + x) : (m68k_register_t)(M68K_REG_A0 + x - CR_A0));
        c = x < CR_A0 ? w->d[x] : w->a[x - CR_A0];
        if ((g ^ c) & chk[k].mask) return 0;
    }
    return 1;
}
/* run until the machine is where the C ended. wantpc: exit PC of the capture (0: the capture does not have it) */
static int emu(const f3mem_t *m, const f3regs_t *r, uint32_t pc, uint16_t sr, uint32_t wantpc, int haspc, const f3regs_t *w, char *why)
{
    MM = m; m68k_pulse_reset(); m68k_execute(1);
    m68k_set_reg(M68K_REG_SR, sr);
    if (!(sr & 0x2000)) m68k_set_reg(M68K_REG_ISP, rd32(m, 0));    /* user mode: the supervisor stack is empty */
    for (int k = 0; k < 8; k++) { m68k_set_reg((m68k_register_t)(M68K_REG_D0 + k), r->d[k]); m68k_set_reg((m68k_register_t)(M68K_REG_A0 + k), r->a[k]); }
    m68k_set_reg(M68K_REG_PC, pc);
    uint32_t sp0 = r->a[7], ret = rd32(m, sp0); int match = 0, cmp = 0; uint32_t since = 0; why[0] = 0;
    for (int k = 0; k < tn; k++) cur[tl[k]] = 0;
    tn = 0;
    for (uint32_t n = 0; n < limit_ins; n++) {
        uint32_t q = m68k_get_reg(0, M68K_REG_PC) >> 1;
        if (q < 0x100000u && !cur[q] && tn < 400000) { cur[q] = 1; tl[tn++] = q; }
        if (n < 60 && getenv("RR_TRACE")) printf("T %06X sr %04X a7 %06X\n", m68k_get_reg(0, M68K_REG_PC), m68k_get_reg(0, M68K_REG_SR), m68k_get_reg(0, M68K_REG_A7));
        m68k_execute(1);
        if (m->eeprom) f3_eeprom_advance(m->eeprom, 500);
        uint32_t p = m68k_get_reg(0, M68K_REG_PC), sp = m68k_get_reg(0, M68K_REG_A7);
        int back = !haspc && p == ret && sp > sp0;
        if ((haspc ? p == wantpc : 1) && same_regs(w) && cmp < 20000) {
            cmp++;
            if (same_mem()) { if (haspc || back) return 0; if (!match) {   /* capture without exit PC: the end is here, or behind the bra/jmp that leaves */
                uint32_t op = rd16(m, p), q2 = p >> 1; match = tn;
                if (((op & 0xFF00u) == 0x6000u || (op & 0xFFC0u) == 0x4EC0u) && q2 < 0x100000u && !cur[q2]) match = tn + 1;
            } }
        }
        if (back) {
            if (match) break;
            snprintf(why, 200, "returns with another state"); return -1;
        }
        if (match && ++since > 20000) break;
        if (haspc && p == wantpc && !why[0]) {
            int k = 0; for (; k < 16; k++) {
                uint32_t g = m68k_get_reg(0, k < 8 ? (m68k_register_t)(M68K_REG_D0 + k) : (m68k_register_t)(M68K_REG_A0 + k - 8)), c = k < 8 ? w->d[k] : w->a[k - 8];
                if (g != c) { snprintf(why, 200, "at exit %06X %c%d C %08X ROM %08X", p, k < 8 ? 'D' : 'A', k & 7, c, g); break; }
            }
            if (k == 16) {
                static const uint32_t base[NB] = { F3_WRAM_BASE, F3_GFX_BASE, F3_SPR_BASE, F3_DPRAM_BASE, F3_PAL_BASE }; int n = 0; uint32_t at = 0;
                for (int b = 0; b < NB; b++) if (!b || have[b]) for (size_t x = 0; x < SZ[b]; x++) if (A[b][x] != B[b][x]) {
                    uint32_t y = base[b] + (uint32_t)x; if (!b && y >= stlo && y < sthi) continue; if (!n++) at = y; }
                snprintf(why, 200, "at exit %06X memory differs from %06X (%d bytes)", p, at, n);
            }
        }
        if (p >= 0x200000u || (p & 1)) { if (match) break; if (!why[0]) snprintf(why, 200, "ROM leaves the program at %06X", p); return -1; }
    }
    if (match) { for (int k = match; k < tn; k++) cur[tl[k]] = 0; if (match < tn) tn = match; return 0; }
    if (!why[0]) snprintf(why, 200, "never reaches the end of the C");
    return -2;
}
int main(int ac, char **av)
{
    long rl; uint8_t *rom = slurp(GAME_ROM, &rl); int part = atoi(av[1]), parts = atoi(av[2]); const char *only = ac > 3 ? av[3] : 0;
    m68k_init(); m68k_set_cpu_type(M68K_CPU_TYPE_68EC020);
    struct sigaction sa; memset(&sa, 0, sizeof sa); sa.sa_handler = onsig; sa.sa_flags = SA_NODEFER;
    sigaction(SIGVTALRM, &sa, 0); sigaction(SIGSEGV, &sa, 0); sigaction(SIGBUS, &sa, 0); sigaction(SIGFPE, &sa, 0);
    for (int k = 0; k < NB; k++) { P[k] = malloc(SZ[k]); A[k] = malloc(SZ[k]); B[k] = malloc(SZ[k]); }
    setvbuf(stdout, 0, _IOLBF, 0);
    size_t N = sizeof fns / sizeof fns[0];
    for (size_t q = 0; q < N; q++) {
        const fn_entry_t *e = &fns[q]; capture_t c; char why[256] = "", w1[256];
        if ((int)(q % (size_t)parts) != part || (only && !strstr(e->name, only))) continue;
        if (cap_load(&c, e->cap) || !c.pairs) { printf("E %s\t0 0 0 0 0 0\t%s\tno capture files\n", e->name, e->cap); continue; }
        const char *hx = strstr(e->name, "0x"); uint32_t f = hx ? (uint32_t)strtoul(hx, 0, 16) : 0; chk = e->out;
        int exc = e->out[CR_SR].mask != 0, ok = 0, fr = 0, un = 0, di = 0, li = 0, one = 1;
        for (int i = 0; i < c.pairs; i++) if ((unsigned)(c.fpost[i] - c.fpre[i]) != 1u) one = 0;
        for (int i = 0; i < c.pairs; i++) {
            unsigned adv = c.fpost[i] - c.fpre[i];
            if (adv && !(one && adv == 1)) { fr++; if (!why[0]) strcpy(why, "crosses a frame (interrupt inside)"); continue; }
            for (int k = 0; k < NB; k++) memset(P[k], 0, SZ[k]);
            memcpy(P[0], cap_wram(&c, i, 0), SZ[0]);
            if ((have[1] = c.gfx != 0)) memcpy(P[1], cap_gfx(&c, i, 0), SZ[1]);
            if ((have[2] = c.spr != 0)) memcpy(P[2], cap_spr(&c, i, 0), SZ[2]);
            if ((have[3] = c.dpram != 0)) memcpy(P[3], cap_dpram(&c, i, 0), SZ[3]);
            if ((have[4] = c.pal != 0)) memcpy(P[4], cap_pal(&c, i, 0), SZ[4]);
            for (int k = 0; k < NB; k++) memcpy(A[k], P[k], SZ[k]);
            f3regs_t r = {0}, ra; f3_eeprom_t e0, ea, eb; uint8_t dout;
            if (c.eep) { cap_eeprom(&c, i, 0, &e0, &r.sr, &dout); ea = e0; }
            for (int k = 0; k < 8; k++) { r.d[k] = c.pre[i][CR_D0 + k]; r.a[k] = c.pre[i][CR_A0 + k]; }
            r.pc = c.pcpre[i]; if (c.srpre) r.sr = c.srpre[i];
            f3mem_t ma = { A[0], rom, A[3], A[2], A[1], A[4], c.eep ? &ea : 0 }, mb = { B[0], rom, B[3], B[2], B[1], B[4], c.eep ? &eb : 0 };
            int sig, rc = -1;
            cur_cap = e->cap; cur_pair = i; skip_lo = skip_hi = 0; const uint8_t *pp = pair_ports();
            img0 = pp; if (pp) memcpy(img, pp, sizeof img);
            f3_set_mmio_ports(pp ? img : 0); ra = r;
            arm(40000); if ((sig = sigsetjmp(jb, 1)) == 0) rc = e->fn(&ma, &ra); arm(0);
            if (sig || rc < 0) { un++; if (!why[0]) strcpy(why, sig ? "C crashes or loops" : "C returns -1 (stops there)"); continue; }
            uint32_t sp = r.a[7]; stlo = exc ? sp : sp - 0x100u; sthi = sp;
            int haspc = c.pcpost[i] != 0 || c.pcpre[i] != 0; uint32_t pc = r.pc ? r.pc : f;
            /* a capture without SR: mode and flags of the caller are unknown */
            static const uint16_t cc[] = { 0x2000, 0x2004, 0x2008, 0x2001, 0x2009, 0x2010, 0x2011, 0x2002, 0x2015, 0 };
            int er = -1; w1[0] = 0;
            for (int t = 0; t < (r.sr ? 1 : 10) && er; t++) {
                for (int k = 0; k < NB; k++) memcpy(B[k], P[k], SZ[k]);
                if (pp) memcpy(img, pp, sizeof img);
                if (c.eep) eb = e0;
                char w2[256] = ""; er = -2;
                arm(40000); if ((sig = sigsetjmp(jb, 1)) == 0) er = emu(&mb, &r, pc, r.sr ? r.sr : cc[t], c.pcpost[i], haspc, &ra, w2); arm(0);
                if (sig) strcpy(w2, "time limit");
                if (!t) strcpy(w1, w2);
                if (getenv("RR_DEBUG")) printf("  try %d er %d %s\n", t, er, w2);
                if (er == -2 && t < 9 && t) t = 8;
            }
            if (er) { if (er == -2) li++; else di++; if (!why[0]) snprintf(why, sizeof why, "pair %d: %.200s", i, w1); continue; }
            ok++;
            for (int k = 0; k < tn; k++) if (!first[tl[k]]) first[tl[k]] = (uint16_t)(q + 1);
        }
        printf("E %s\t%d %d %d %d %d %d\t%s\t%s\n", e->name, c.pairs, ok, fr, un, di, li, e->cap, why);
        cap_free(&c);
    }
    for (uint32_t x = 0; x < 0x100000u; x++) if (first[x]) printf("A %06X %s\n", x * 2, fns[first[x] - 1].cap + strlen("kaiserkn/work/ram/"));
    printf("END\n"); return 0;
}
