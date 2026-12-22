#include "kk_auto.h"

/* ROM 0x087ECA: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_087ECA(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x00087ECAu: goto L087ECA;
    case 0x00087EF8u: goto L087EF8;
    case 0x00087F26u: goto L087F26;
    case 0x00087F2Eu: goto L087F2E;
    case 0x00087F3Cu: goto L087F3C;
    case 0x00087F48u: goto L087F48;
    default: return -1;
    }
L087ECA:
    /* 0x087ECA move.l #$ff900000, d0 */ r->d[0] = 0xFF900000u;
    /* 0x087ED0 move.l #$ff400000, d1 */ r->d[1] = 0xFF400000u;
    /* 0x087ED6 move.l #$ff900000, d2 */ r->d[2] = 0xFF900000u;
    /* 0x087EDC move.l #$3000000, d3 */ r->d[3] = 0x03000000u;
    /* 0x087EE2 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x087EE4 move.w #$100, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x100u);
    /* 0x087EE8 moveq #$2, d6 */ r->d[6] = 0x2u;
    /* 0x087EEA moveq #$3c, d7 */ r->d[7] = 0x3Cu;
    /* 0x087EEC lea.l $41a550.l, a1 */ r->a[1] = 0x0041A550u;
    /* 0x087EF2 jsr $43c72.l */ push_long(m, r, 0x00087EF8u); r->pc = 0x00043C72u; return 0;
L087EF8:
    /* 0x087EF8 move.l #$ff900000, d0 */ r->d[0] = 0xFF900000u;
    /* 0x087EFE move.l #$3000000, d1 */ r->d[1] = 0x03000000u;
    /* 0x087F04 move.l #$430000, d2 */ r->d[2] = 0x00430000u;
    /* 0x087F0A move.l #$3000000, d3 */ r->d[3] = 0x03000000u;
    /* 0x087F10 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x087F12 move.w #$13c, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x13Cu);
    /* 0x087F16 moveq #$2, d6 */ r->d[6] = 0x2u;
    /* 0x087F18 moveq #$38, d7 */ r->d[7] = 0x38u;
    /* 0x087F1A lea.l $41a950.l, a1 */ r->a[1] = 0x0041A950u;
    /* 0x087F20 jsr $43c72.l */ push_long(m, r, 0x00087F26u); r->pc = 0x00043C72u; return 0;
L087F26:
    /* 0x087F26 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x087F2A jsr $a86.w */ push_long(m, r, 0x00087F2Eu); r->pc = 0xA86u; return 0;
L087F2E:
    /* 0x087F2E addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x087F30 lea.l $41a550.l, a4 */ r->a[4] = 0x0041A550u;
    /* 0x087F36 jsr $43d12.l */ push_long(m, r, 0x00087F3Cu); r->pc = 0x00043D12u; return 0;
L087F3C:
    /* 0x087F3C lea.l $41a950.l, a4 */ r->a[4] = 0x0041A950u;
    /* 0x087F42 jsr $43d12.l */ push_long(m, r, 0x00087F48u); r->pc = 0x00043D12u; return 0;
L087F48:
    /* 0x087F48 bra.b $87eca */ goto L087ECA;
}
