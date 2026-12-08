/* ROM 0x027CCA: claim one of the 16 effect slots at 0x405044 (0x40 bytes
 * each, first one whose sign word is negative), store the handler pointer
 * table[d3] and the D0-D2 parameters, and clear its counter word.  Slot kind
 * D3 = 4 also pre-computes sine/cosine velocities; no capture reaches it. */
#include "gl_auto.h"

int Gl_027CCA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0;

    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(r->d[3] & 0xFFu); /* 0x027CCA andi.w #$ff,d3 */
    if ((r->d[3] & 0xFFFFu) == 0u) {                /* 0x027CCE beq $27cbc */
        /* exits through the tail of the previous routine: not decompiled */
        r->a[7] = sp + 4u;
        return -1;
    }
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x000Fu;    /* 0x027CD0 move.w #$f,d4 */
    a0 = a5 - 0x2FBCu;                              /* 0x027CD4 lea -$2fbc(a5),a0 */

    for (;;) {
        if ((int16_t)rd16(m, a0) < 0) {             /* 0x027CD8 tst.w (a0) ; 0x027CDA bmi $27ce6 */
            break;
        }
        a0 += 0x40u;                                /* 0x027CDC lea $40(a0),a0 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((r->d[4] & 0xFFFFu) - 1u);
        if ((r->d[4] & 0xFFFFu) == 0xFFFFu) {       /* 0x027CE0 dbra d4 */
            r->a[0] = a0;
            r->a[7] = sp + 4u;                      /* 0x027CE4 rts */
            return 0;
        }
    }

    r->a[0] = a0;
    wr32(m, a0, rd32(m, 0x027C78u + (r->d[3] & 0xFFFFu) * 4u)); /* 0x027CE6 move.l tbl(pc,d3.w*4),(a0) */
    wr32(m, a0 + 4u, r->d[0]);                      /* 0x027CEA movem.l d0-d2,$4(a0) */
    wr32(m, a0 + 8u, r->d[1]);
    wr32(m, a0 + 12u, r->d[2]);
    wr16(m, a0 + 0x1Cu, 0u);                        /* 0x027CF0 clr.w $1c(a0) */

    if ((r->d[3] & 0xFFFFu) != 4u) {                /* 0x027CF4 cmpi.w #$4,d3 ; 0x027CF8 beq */
        r->a[7] = sp + 4u;                          /* 0x027CFA rts */
        return 0;
    }

    /* 0x027CFC..0x027D34: mode 4 also seeds the two velocity fields from the
     * sine/cosine tables; 0xAFA4 is not translated (no capture reaches it). */
    r->a[1] = a0;                                   /* 0x027CFC lea (a0),a1 */
    r->d[2] = 0u;                                   /* 0x027CFE moveq #$0,d2 */
    r->d[3] = 0x00001000u;                          /* 0x027D00 move.l #$1000,d3 */
    push_long(m, r, 0x00027D0Cu);                   /* 0x027D06 jsr $afa4 */
    return -1;
}
