/* ROM 0x098902: run sub-handler via 0x09A62E, mark A5+0x30CE done, and re-arm A5+0x30CA = 0x098902. */
#include "pb_auto.h"

/* ROM 0x09A6C2: update player confirmation flags and draw character intro overlay. */
static int sub_09A6C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd8(m, a5 + 0x30FDu) != 0u) {               /* 0x09A6C2..0x09A6C6 tst.b $30fd(a5) ; beq.b $9a6ce */
        push_long(m, r, 0x0009A6CEu);               /* 0x09A6C8 jsr $98920.l */
        if ((rc = Pb_098920(m, r)) < 0) {
            return rc;
        }
    }
    push_long(m, r, 0x0009A6D4u);                   /* 0x09A6CE jsr $8a6c0.l */
    if ((rc = Pb_08A6C0(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x09A6D4 rts */
    return 0;
}

/* ROM 0x09A62E: dispatch A5+0x30EC handler. */
static int sub_09A62E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 + 0x30ECu);            /* 0x09A62E movea.l $30ec(a5), a0 */
    int rc;

    r->a[0] = a0;
    push_long(m, r, 0x0009A634u);                   /* 0x09A632 jsr (a0) */
    switch (a0) {
    case 0x0009A636u:
        if ((rc = Pb_09A636(m, r)) < 0) return rc;
        break;
    case 0x0009A660u:
        wr32(m, a5 + 0x30ECu, 0x0009A66Au);         /* 0x09A660 move.l #$9a66a, $30ec(a5) */
        r->a[7] += 4u;                              /* 0x09A668 rts */
        break;
    case 0x0009A66Au:
        push_long(m, r, 0x0009A66Eu);               /* 0x09A66A bsr.w $9a6c2 */
        if ((rc = sub_09A6C2(m, r)) < 0) return rc;
        if (rd8(m, a5 + 0x30FDu) == 0u) {           /* 0x09A66E..0x09A672 */
            wr32(m, a5 + 0x30ECu, 0x0009A66Au);     /* 0x09A660 */
        } else {
            wr32(m, a5 + 0x30ECu, 0x0009A67Eu);     /* 0x09A674 */
        }
        r->a[7] += 4u;                              /* 0x09A67C rts */
        break;
    case 0x0009A67Eu:
        push_long(m, r, 0x0009A682u);               /* 0x09A67E bsr.w $9a6c2 */
        if ((rc = sub_09A6C2(m, r)) < 0) return rc;
        if (rd8(m, a5 + 0x30CFu) == 0u) {           /* 0x09A682..0x09A686 */
            wr32(m, a5 + 0x30ECu, 0x0009A67Eu);     /* 0x09A674 */
        } else {
            wr32(m, a5 + 0x30ECu, 0x0009A692u);     /* 0x09A688 */
        }
        r->a[7] += 4u;                              /* 0x09A690 rts */
        break;
    case 0x0009A692u:
        wr8(m, a5 + 0x30FEu, 0xFFu);                /* 0x09A692 st.b $30fe(a5) */
        push_long(m, r, 0x0009A69Cu);               /* 0x09A696 jsr $8a6c0.l */
        if ((rc = Pb_08A6C0(m, r)) < 0) return rc;
        wr32(m, a5 + 0x30ECu, 0x0009A6A6u);         /* 0x09A69C move.l #$9a6a6, $30ec(a5) */
        r->a[7] += 4u;                              /* 0x09A6A4 rts */
        break;
    case 0x0009A6A6u:
        if ((rc = Pb_09A6A6(m, r)) < 0) return rc;
        break;
    case 0x0009A6C0u:
        push_long(m, r, 0x0009A6B6u);               /* 0x09A6C0 bra.b $9a6b0 ; jsr $8a6c0.l */
        if ((rc = Pb_08A6C0(m, r)) < 0) return rc;
        wr32(m, a5 + 0x30ECu, 0x0009A6C0u);         /* 0x09A6B6 move.l #$9a6c0, $30ec(a5) */
        r->a[7] += 4u;                              /* 0x09A6BE rts */
        break;
    default:
        return -1;
    }

    r->a[7] += 4u;                                  /* 0x09A634 rts */
    return 0;
}

int Pb_098902(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x00098908u);                   /* 0x098902 jsr $9a62e.l */
    if ((rc = sub_09A62E(m, r)) < 0) {
        return rc;
    }
    wr8(m, a5 + 0x30CEu, 0xFFu);                    /* 0x098908 st.b $30ce(a5) */
    wr32(m, a5 + 0x30CAu, 0x00098902u);             /* 0x09890C..0x0988F8 move.l #$98902, $30ca(a5) */
    r->a[7] += 4u;                                  /* 0x098900 rts */
    return 0;
}
