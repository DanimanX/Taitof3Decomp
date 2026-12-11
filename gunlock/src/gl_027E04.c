/* ROM 0x027E04: initialise homing/angled projectile state and hand off to 0x027E88 */
#include "gl_auto.h"

static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);  /* 0x009E52 andi.w #$ff,d0 */

    r->a[0] = 0x00009EF6u;                         /* 0x009E4E lea $9ef6(pc),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u); /* 0x009E56..0x009E5A */
    r->a[7] += 4u;                                 /* 0x009E5C rts */
}

static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);  /* 0x009E62 andi.w #$ff,d0 */

    r->a[0] = 0x00009F76u;                         /* 0x009E5E lea $9f76(pc),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u); /* 0x009E66..0x009E6A */
    r->a[7] += 4u;                                 /* 0x009E6C rts */
}

int Gl_027E04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t d0b, d2b;
    int32_t v;

    wr32(m, a4 + 0x0030u, 0x000C0188u);            /* 0x027E04 move.l #$c0188,$30(a4) */

    push_long(m, r, 0x00027E1Au);                  /* 0x027E16 jsr $28116(pc) */
    if (Gl_028116(m, r) < 0) {
        return -1;
    }

    wr32(m, a4 + 0x002Cu, 0u);                     /* 0x027E1A clr.l $2c(a4) */
    wr32(m, a4 + 0x0028u, 0x00020000u);            /* 0x027E1E move.l #$20000,$28(a4) */

    push_long(m, r, 0x00027E2Au);                  /* 0x027E26 jsr $2808e(pc) */
    if (Gl_02808E(m, r) < 0) {
        return -1;
    }

    d2b = (uint8_t)((r->d[2] & 0xFFu) + 0x80u);    /* 0x027E2A addi.b #$80,d2 */
    d0b = rd8(m, a5 - 0x7F08u);                    /* 0x027E2E move.b -$7f08(a5),d0 */
    if ((d0b & 0x80u) != 0u) {                     /* 0x027E32 btst #7,d0 ; beq $27e44 */
        d0b = (uint8_t)((d0b & 0x0Fu) + 0x10u);    /* 0x027E38..0x027E3C */
        d2b = (uint8_t)(d2b + d0b);                /* 0x027E40 add.b d0,d2 */
    } else {
        d0b = (uint8_t)((d0b & 0x0Fu) + 0x10u);    /* 0x027E44..0x027E48 */
        d2b = (uint8_t)(d2b - d0b);                /* 0x027E4C sub.b d0,d2 */
    }
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); /* 0x027E4E move.w d2,d0 */
    push_long(m, r, 0x00027E56u);                  /* 0x027E50 jsr $9e5e.l */
    sGl_009E5E(m, r);
    v = (int32_t)r->d[0] >> 4;                     /* 0x027E56 asr.l #4,d0 */
    r->d[1] = (uint32_t)(v >> 2);                  /* 0x027E58..0x027E5A asr.l #2,d1 */
    v -= (int32_t)r->d[1];                         /* 0x027E5C sub.l d1,d0 */
    r->d[0] = (uint32_t)v;
    wr32(m, a4 + 0x0010u, r->d[0]);                /* 0x027E5E move.l d0,$10(a4) */

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); /* 0x027E62 move.w d2,d0 */
    push_long(m, r, 0x00027E6Au);                  /* 0x027E64 jsr $9e4e.l */
    sGl_009E4E(m, r);
    v = (int32_t)r->d[0] >> 4;                     /* 0x027E6A asr.l #4,d0 */
    r->d[1] = (uint32_t)(v >> 3);                  /* 0x027E6C..0x027E6E asr.l #3,d1 */
    v -= (int32_t)r->d[1];                         /* 0x027E70 sub.l d1,d0 */
    r->d[0] = (uint32_t)v;
    wr32(m, a4 + 0x0014u, r->d[0]);                /* 0x027E72 move.l d0,$14(a4) */
    if (v < 0) {                                   /* 0x027E76 bpl.b $27e7c */
        wr32(m, a4 + 0x0014u, (uint32_t)(-v));     /* 0x027E78 neg.l $14(a4) */
    }

    wr16(m, a4 + 0x001Cu, 0x005Au);                /* 0x027E7C move.w #$5a,$1c(a4) */
    wr32(m, a4, 0x00027E88u);                      /* 0x027E82 move.l #$27e88,(a4) */
    return Gl_027E88(m, r);
}
