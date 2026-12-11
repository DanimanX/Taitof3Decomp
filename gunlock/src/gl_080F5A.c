/* ROM 0x080F5A: Decay boss wing timer and update wing sprite bank before common boss update. */
#include "gl_auto.h"

static int tail_080778(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v60 = rd16(m, a4 + 0x60u);

    if ((int16_t)v60 >= 0) {
        wr16(m, a4 + 0x60u, (uint16_t)(v60 + 1u));
    }
    return Gl_08076E(m, r);
}

int Gl_080F5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x78u) - 2u);     /* 0x080F5A subq.w #$2, $78(a4) */
    wr16(m, a4 + 0x78u, w);
    if ((int16_t)w < 0) {                          /* 0x080F5E bpl.b $80f70 */
        wr16(m, a4 + 0x78u, 0u);                   /* 0x080F60 clr.w $78(a4) */
        wr32(m, a4 + 0x04u, 0x00080F86u);          /* 0x080F64 move.l #$80f86, $4(a4) */
        wr8(m, a4 + 0x112u, 0xFFu);                /* 0x080F6C st.b $112(a4) */
    }
    r->d[2] = 2u;                                  /* 0x080F70 moveq #$2, d2 */
    r->a[0] = 0x0007E5CAu;                         /* 0x080F72 lea.l $7e5ca(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x46C4u);          /* 0x080F76 move.w #$46c4, d0 */
    r->d[1] = 0xEu;                                /* 0x080F7A moveq #$e, d1 */
    push_long(m, r, 0x00080F82u);                  /* 0x080F7C jsr $2cca.l */
    if (Gl_002CCA(m, r) < 0) return -1;
    return tail_080778(m, r);                      /* 0x080F82 jmp $80778(pc) */
}
