/* ROM 0x016124: initialize fighter action 0x48 state A2 via 0x0066D0, optionally trigger sounds 0x2A/0xAE via 0x007C16 and launch velocity when A4+6 != 0, stopping at 0x0161C2 (before yielding inside 0x0066DE). */
#include "kk_auto.h"

int Kk_016124(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x0161C6u) goto L_0161C6;                         /* back from the frame wait inside 0x0066DE */
    wr16(m, a2 + 0x5Au, 0x0048u);                                  /* 0x016124 move.w #$48, $5a(a2) */
    push_long(m, r, 0x0001612Eu);                                  /* 0x01612A jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & ~0x04u));    /* 0x01612E bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x08u, 0x0058u);                                  /* 0x016134 move.w #$58, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01613A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01613E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x016142 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x016146 clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0006u);                                  /* 0x01614A move.w #$6, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x016150 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x016154 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x01615A clr.w $54(a2) */

L_01615E:
    if (rd16(m, a2 + 0x54u) != 0u) {                               /* 0x01615E..0x016162 tst.w $54(a2) ; bne.b $161d0 */
        wr16(m, a2 + 0x5Cu, 0u);                                   /* 0x0161D0 clr.w $5c(a2) */
        r->pc = 0x005D4Au; return 0;                               /* 0x0161D4 jmp $5d4a.w */
    }
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) {                       /* 0x016164..0x016168 tst.l $8(a2) ; ble.b $161c8 */
        wr16(m, a2 + 0x5Cu, 0u);                                   /* 0x0161C8 clr.w $5c(a2) */
        r->pc = 0x005A70u; return 0;                               /* 0x0161CC jmp $5a70.w */
    }
    if (rd16(m, a2 + 0x3Cu) == 0u &&                               /* 0x01616A..0x01616E tst.w $3c(a2) ; bne.b $161c2 */
        rd8(m, r->a[4] + 0x06u) != 0u) {                                /* 0x016170..0x016174 tst.b $6(a4) ; beq.b $161c2 */
        push_long(m, r, r->d[0]);                                  /* 0x016176 movem.l d0, -(a7) */
        r->d[0] = set_word(r->d[0], 0x002Au);                      /* 0x01617A move.w #$2a, d0 */
        push_long(m, r, 0x00016184u);                              /* 0x01617E jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x016184 movem.l (a7)+, d0 */
        r->a[7] += 4u;

        push_long(m, r, r->d[0]);                                  /* 0x016188 movem.l d0, -(a7) */
        r->d[0] = set_word(r->d[0], 0x00AEu);                      /* 0x01618C move.w #$ae, d0 */
        push_long(m, r, 0x00016196u);                              /* 0x016190 jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x016196 movem.l (a7)+, d0 */
        r->a[7] += 4u;

        wr32(m, a2 + 0x08u, 0x00600000u);                          /* 0x01619A move.l #$600000, $8(a2) */
        wr32(m, a2 + 0x3Cu, 0xFFFB8000u);                          /* 0x0161A2 move.l #$fffb8000, $3c(a2) */
        wr32(m, a2 + 0x34u, 0xFFFB8000u);                          /* 0x0161AA move.l #$fffb8000, $34(a2) */
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {                  /* 0x0161B2..0x0161B8 btst.b #$0, $c(a2) ; bne.b $161c2 */
            wr32(m, a2 + 0x34u, 0x00048000u);                      /* 0x0161BA move.l #$48000, $34(a2) */
        }
    }

    push_long(m, r, 0x0161C6u);                                    /* 0x0161C2 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at 0x0161C6 */
L_0161C6:
    goto L_01615E;                                                 /* 0x0161C6 bra.b $1615e */
}
