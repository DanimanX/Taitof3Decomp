/* ROM 0x06398A: update 5 motion slots (0..4) via 0x05DE70 and draw 16 HUD/portrait sprite slots via helpers 0x063A50..0x063B76 (0x05FB8A). */
#include "kk_auto.h"

static int sKk_slot(const f3mem_t *m, f3regs_t *r, uint32_t d4, uint32_t d0, uint32_t ret_addr)
{
    r->d[4] = d4;                                                  /* move.l #d4, d4 */
    r->d[0] = d0;                                                  /* move.l #d0, d0 */
    push_long(m, r, ret_addr);                                     /* jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* rts */
    return 0;
}

int Kk_06398A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = 0x00030000u;                                         /* 0x06398A move.l #$30000, d0 */
    push_long(m, r, 0x00063996u);                                  /* 0x063990 jsr $5de70.l */
    if (Kk_05DE70(m, r) < 0) return -1;
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                      /* 0x063996 move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x06399A swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                      /* 0x06399C move.w d1, $6782(a5) */
    push_long(m, r, 0x000639A6u);                                  /* 0x0639A0 jsr $63a64.l */
    if (sKk_slot(m, r, 0x68680000u, 0x80040038u, 0x00063A76u) < 0) return -1; /* 0x063A64 */
    push_long(m, r, 0x000639ACu);                                  /* 0x0639A6 jsr $63b26.l */
    if (sKk_slot(m, r, 0x80800000u, 0x800E0049u, 0x00063B38u) < 0) return -1; /* 0x063B26 */
    push_long(m, r, 0x000639B2u);                                  /* 0x0639AC jsr $63b3a.l */
    if (sKk_slot(m, r, 0x80800000u, 0x800F004Au, 0x00063B4Cu) < 0) return -1; /* 0x063B3A */

    r->d[0] = 0x00040001u;                                         /* 0x0639B2 move.l #$40001, d0 */
    push_long(m, r, 0x000639BEu);                                  /* 0x0639B8 jsr $5de70.l */
    if (Kk_05DE70(m, r) < 0) return -1;
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                      /* 0x0639BE move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x0639C2 swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                      /* 0x0639C4 move.w d1, $6782(a5) */
    push_long(m, r, 0x000639CEu);                                  /* 0x0639C8 jsr $63a78.l */
    if (sKk_slot(m, r, 0x68680000u, 0x80050039u, 0x00063A8Au) < 0) return -1; /* 0x063A78 */
    push_long(m, r, 0x000639D4u);                                  /* 0x0639CE jsr $63b4e.l */
    if (sKk_slot(m, r, 0x80800000u, 0x8000004Bu, 0x00063B60u) < 0) return -1; /* 0x063B4E */
    push_long(m, r, 0x000639DAu);                                  /* 0x0639D4 jsr $63b62.l */
    if (sKk_slot(m, r, 0x80800000u, 0x8001004Cu, 0x00063B74u) < 0) return -1; /* 0x063B62 */

    r->d[0] = 0x00050002u;                                         /* 0x0639DA move.l #$50002, d0 */
    push_long(m, r, 0x000639E6u);                                  /* 0x0639E0 jsr $5de70.l */
    if (Kk_05DE70(m, r) < 0) return -1;
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                      /* 0x0639E6 move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x0639EA swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                      /* 0x0639EC move.w d1, $6782(a5) */
    push_long(m, r, 0x000639F6u);                                  /* 0x0639F0 jsr $63ac2.l */
    if (sKk_slot(m, r, 0x50500000u, 0x80080044u, 0x00063AD4u) < 0) return -1; /* 0x063AC2 */
    push_long(m, r, 0x000639FCu);                                  /* 0x0639F6 jsr $63ad6.l */
    if (sKk_slot(m, r, 0x50500000u, 0x800A0045u, 0x00063AE8u) < 0) return -1; /* 0x063AD6 */
    push_long(m, r, 0x00063A02u);                                  /* 0x0639FC jsr $63aa0.l */
    if (sKk_slot(m, r, 0x68680000u, 0x8007003Bu, 0x00063AB2u) < 0) return -1; /* 0x063AA0 */
    push_long(m, r, 0x00063A08u);                                  /* 0x063A02 jsr $63b76.l */
    if (sKk_slot(m, r, 0x80800000u, 0x8002004Du, 0x00063B88u) < 0) return -1; /* 0x063B76 */

    r->d[0] = 0x00060003u;                                         /* 0x063A08 move.l #$60003, d0 */
    push_long(m, r, 0x00063A14u);                                  /* 0x063A0E jsr $5de70.l */
    if (Kk_05DE70(m, r) < 0) return -1;
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                      /* 0x063A14 move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x063A18 swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                      /* 0x063A1A move.w d1, $6782(a5) */
    push_long(m, r, 0x00063A24u);                                  /* 0x063A1E jsr $63aea.l */
    if (sKk_slot(m, r, 0x50500000u, 0x800B0046u, 0x00063AFCu) < 0) return -1; /* 0x063AEA */
    push_long(m, r, 0x00063A2Au);                                  /* 0x063A24 jsr $63afe.l */
    if (sKk_slot(m, r, 0x50500000u, 0x800C0047u, 0x00063B10u) < 0) return -1; /* 0x063AFE */
    push_long(m, r, 0x00063A30u);                                  /* 0x063A2A jsr $63a8c.l */
    if (sKk_slot(m, r, 0x68680000u, 0x8006003Au, 0x00063A9Eu) < 0) return -1; /* 0x063A8C */

    r->d[0] = 0x000A0004u;                                         /* 0x063A30 move.l #$a0004, d0 */
    push_long(m, r, 0x00063A3Cu);                                  /* 0x063A36 jsr $5de70.l */
    if (Kk_05DE70(m, r) < 0) return -1;
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                      /* 0x063A3C move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x063A40 swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                      /* 0x063A42 move.w d1, $6782(a5) */
    push_long(m, r, 0x00063A4Au);                                  /* 0x063A46 jsr $63a50(pc) */
    if (sKk_slot(m, r, 0x68680000u, 0x80030037u, 0x00063A62u) < 0) return -1; /* 0x063A50 */
    push_long(m, r, 0x00063A4Eu);                                  /* 0x063A4A jsr $63b12(pc) */
    if (sKk_slot(m, r, 0x50500000u, 0x800D0048u, 0x00063B24u) < 0) return -1; /* 0x063B12 */

    r->a[7] += 4u;                                                 /* 0x063A4E rts */
    return 0;
}
