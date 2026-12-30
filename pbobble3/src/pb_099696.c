/* ROM 0x099696: poll A5+0x30CF / A5-0x03EE bitmask; trigger palette fades via Pb_0994AC and Pb_003020 or clear fades via Pb_002EE4 and advance state A5+0x30D6. */
#include "pb_auto.h"

int Pb_099696(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t flag = rd8(m, a5 + 0x30CFu);            /* 0x099696 tst.b $30cf(a5) */

    wr8(m, a5 + 0x30E2u, (flag != 0u) ? 0xFFu : 0x00u); /* 0x09969A sne.b $30e2(a5) */
    if (flag != 0u) {                               /* 0x09969E bne.w $99706 */
        push_long(m, r, 0x0009970Cu);               /* 0x099706 jsr $2ee4.l */
        if (Pb_002EE4(m, r) < 0) {
            return -1;
        }
        wr32(m, a5 + 0x30D6u, 0x00099716u);         /* 0x09970C move.l #$99716, $30d6(a5) */
        r->a[7] += 4u;                              /* 0x099714 rts */
        return 0;
    }

    push_long(m, r, r->d[0]);                       /* 0x0996A2 movem.l d0, -(a7) */
    /* 0x0996A6..0x0996AA move.l -$3ee(a5), d0 ; btst #$7, d0 (flags unused) */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x0996AE movem.l (a7)+, d0 */
    r->a[7] += 4u;

    r->d[0] = rd32(m, a5 - 0x03EEu) & 0x00000180u;  /* 0x0996B2..0x0996B6 move.l -$3ee(a5), d0 ; andi.l #$180, d0 */
    if (r->d[0] != 0x00000180u) {                   /* 0x0996BC..0x0996C2 cmpi.l #$180, d0 ; bne.b $9968c */
        wr32(m, a5 + 0x30D6u, 0x00099696u);         /* 0x09968C move.l #$99696, $30d6(a5) */
        r->a[7] += 4u;                              /* 0x099694 rts */
        return 0;
    }

    push_long(m, r, 0x000996C8u);                   /* 0x0996C4 bsr.w $994ac */
    if (Pb_0994AC(m, r) < 0) {
        return -1;
    }

    push_word(m, r, 0x0010u);                       /* 0x0996C8 move.w #$10, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x0996CC move.w #$5, -(a7) */
    push_word(m, r, 0x01A0u);                       /* 0x0996D0 move.w #$1a0, -(a7) */
    push_long(m, r, 0x00082A74u);                   /* 0x0996D4 move.l #$82a74, -(a7) */
    push_long(m, r, 0x000996E0u);                   /* 0x0996DA jsr $3020.l */
    if (Pb_003020(m, r) < 0) {
        return -1;
    }
    r->a[7] += 10u;                                 /* 0x0996E0 lea.l $a(a7), a7 */

    wr16(m, a5 - 0x03F4u, 0x001Fu);                 /* 0x0996E4 move.w #$1f, -$3f4(a5) */
    wr32(m, a5 + 0x30D6u, 0x000996F4u);             /* 0x0996EA move.l #$996f4, $30d6(a5) */
    r->a[7] += 4u;                                  /* 0x0996F2 rts */
    return 0;
}
