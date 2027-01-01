/* ROM 0x0AD150: draw flipped or unflipped decoration sprite 0x87 at playfield base X (0x28 or 0x70), Y=0xA6 depending on bit 7 of 0x41F83E. */
#include "pb_auto.h"

/* Helper 0x0AE0BE (already validated in pb_0AD1AC.c): fetch first frame pointer A1 and base ID D2.w for animation index D2.w. */
static int sub_0AE0BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    if (d2w == 0xFFFFu) {
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u);
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }
    a1 += 4u;
    r->a[1] = rd32(m, a1);
    r->a[7] += 4u;
    return 0;
}

/* Helper 0x0AE008 (already validated in pb_0AD0EC.c): push playfield-offset coords and sprite params to Pb_002A70, preserving D0-D3. */
static int sub_0AE008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u));
    d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u));
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[3]);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, d1);
    push_word(m, r, d0);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AE02Cu);
    if (Pb_002A70(m, r) < 0)
        return -1;
    r->a[7] += 14u;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;
    return 0;
}

/* Helper 0x0ADFE2 / 0x0ADFF4 (already validated in pb_0AD0EC.c): draw sprite via Pb_002A70 with D3.b set to flip flag (0 or 1). */
static int sub_0ADFE2_flip(const f3mem_t *m, f3regs_t *r, uint8_t flip, uint32_t ret_addr)
{
    push_long(m, r, r->d[3]);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | flip;
    push_long(m, r, ret_addr);
    if (sub_0AE008(m, r) < 0)
        return -1;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

int Pb_0AD150(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    int rc;

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0AD150..0x0AD158 btst.b #$7, $41f83e.l ; bne.b $ad184 */
        r->d[2] = set_word(r->d[2], 0x0087u);       /* 0x0AD15A move.w #$87, d2 */
        push_long(m, r, 0x000AD164u);               /* 0x0AD15E jsr $ae0be.l */
        if ((rc = sub_0AE0BE(m, r)) < 0) {
            return rc;
        }

        d0w = 0x0028u;                              /* 0x0AD164 move.w #$28, d0 */
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0AD168..0x0AD170 cmpi.w #$1, $41f76e.l ; bne.b $ad176 */
            d0w = (uint16_t)(d0w + 0x0048u);        /* 0x0AD172 addi.w #$48, d0 */
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00A6u);       /* 0x0AD176 move.w #$a6, d1 */
        push_long(m, r, 0x000AD180u);               /* 0x0AD17A jsr $adfe2.l */
        if ((rc = sub_0ADFE2_flip(m, r, 0u, 0x000ADFEAu)) < 0) {
            return rc;
        }
        goto L_0AD1AA;                              /* 0x0AD180 bra.w $ad1aa */
    } else {
        r->d[2] = set_word(r->d[2], 0x0087u);       /* 0x0AD184 move.w #$87, d2 */
        push_long(m, r, 0x000AD18Eu);               /* 0x0AD188 jsr $ae0be.l */
        if ((rc = sub_0AE0BE(m, r)) < 0) {
            return rc;
        }

        d0w = 0x0028u;                              /* 0x0AD18E move.w #$28, d0 */
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0AD192..0x0AD19A cmpi.w #$1, $41f76e.l ; bne.b $ad1a0 */
            d0w = (uint16_t)(d0w + 0x0048u);        /* 0x0AD19C addi.w #$48, d0 */
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], 0x00A6u);       /* 0x0AD1A0 move.w #$a6, d1 */
        push_long(m, r, 0x000AD1AAu);               /* 0x0AD1A4 jsr $adff4.l */
        if ((rc = sub_0ADFE2_flip(m, r, 1u, 0x000ADFFEu)) < 0) {
            return rc;
        }
    }

L_0AD1AA:
    r->a[7] += 4u;                                  /* 0x0AD1AA rts */
    return 0;
}
