/* ROM 0x00AA08: task body; countdown timer and draw 0x003E3C/0x00AB0C graphics, yielding each frame via jsr $A86. */
#include "kk_auto.h"

/* The callee refused: the ROM writes an error code and hangs at 0x003E26 (D0 not a sprite code) or 0x003E30 (list full) */
static int sprite_error(const f3mem_t *m, f3regs_t *r)
{
    r->pc = (uint16_t)r->d[0] >= 0x1527u ? 0x003E1Eu : 0x003E28u;
    return Kk_003E1E(m, r);
}

/* ROM 0x00AEA2: return immediately when 1(A2) == 0 (non-zero path not reached by captures). */
static int helper_00AEA2(const f3mem_t *m, f3regs_t *r)
{
    /* 0x00AEA2  tst.b $1(a2) ; 0x00AEA6  beq.b $aea0 */
    if (rd8(m, r->a[2] + 1u) == 0u) {
        r->a[7] += 4u; /* 0x00AEA0  rts */
        return 0;
    }
    /* 0x00AEA8 */
    return -1;
}

int Kk_00AA08(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b, d1b;
    uint16_t d0w, d2w, d6w, d7w;

    switch (r->pc) {
    case 0x0000AA08u:
        goto L_00AA08;
    case 0x0000AAC8u:
        goto L_00AAC8;
    default:
        return -1;
    }

L_00AA08:
    /* 0x00AA08  move.w #$60, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0060u;
    /* 0x00AA0C  lea.l $13a0(a5), a2 */
    r->a[2] = r->a[5] + 0x13A0u;
    /* 0x00AA10  lea.l $138c(a5), a3 */
    r->a[3] = r->a[5] + 0x138Cu;
    /* 0x00AA14  lea.l $1390(a5), a4 */
    r->a[4] = r->a[5] + 0x1390u;
    /* 0x00AA18  sf.b $13ca(a5) */
    wr8(m, r->a[5] + 0x13CAu, 0u);
    /* 0x00AA1C  move.w #$e0, d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x00E0u;
    /* 0x00AA20  tst.b (a2) ; 0x00AA22  beq.w $ac06 */
    if (rd8(m, r->a[2]) == 0u) {
        /* 0x00AC06 */
        return -1;
    }
    /* 0x00AA26  tst.b -$7ef4(a5) ; 0x00AA2A  beq.w $ab86 */
    if (rd8(m, r->a[5] - 0x7EF4u) == 0u) {
        /* 0x00AB86 */
        return -1;
    }
    /* 0x00AA2E  st.b $13cf(a5) */
    wr8(m, r->a[5] + 0x13CFu, 0xFFu);
    /* 0x00AA32  moveq #$9, d6 */
    r->d[6] = 9u;
    /* 0x00AA34  move.w #$3c, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x003Cu;

L_00AA38:
    /* 0x00AA38  move.b (a3), d0 */
    d0b = rd8(m, r->a[3]);
    /* 0x00AA3A  move.b $1(a3), d1 */
    d1b = rd8(m, r->a[3] + 1u);
    /* 0x00AA3E  andi.b #$70, d0 */
    d0b &= 0x70u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    /* 0x00AA42  andi.b #$70, d1 */
    d1b &= 0x70u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    /* 0x00AA46  cmpi.b #$70, d1 ; 0x00AA4A  beq.b $aa54 */
    if (d1b != 0x70u && d0b != d1b) {
        /* 0x00AA4C  cmp.b d0, d1 ; 0x00AA4E  beq.b $aa54 */
        /* 0x00AA50  moveq #$1, d7 */
        r->d[7] = 1u;
        /* 0x00AA50  moveq #$1, d7 ; 0x00AA52  bra.b $aa6e */
        goto L_00AA6E;
    }

    /* 0x00AA54  move.b (a4), d0 */
    d0b = rd8(m, r->a[4]);
    /* 0x00AA56  move.b $1(a4), d1 */
    d1b = rd8(m, r->a[4] + 1u);
    /* 0x00AA5A  andi.b #$7, d0 */
    d0b &= 0x07u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    /* 0x00AA5E  andi.b #$7, d1 */
    d1b &= 0x07u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    /* 0x00AA62  cmpi.b #$7, d0 ; 0x00AA66  bne.b $aa6e */
    /* 0x00AA68  cmp.b d0, d1 ; 0x00AA6A  beq.b $aa6e */
    if (d0b == 0x07u && d0b != d1b) {
        /* 0x00AA6C  moveq #$1, d7 */
        r->d[7] = 1u;
    }

L_00AA6E:
    /* 0x00AA6E  subq.w #$1, d7 */
    d7w = (uint16_t)((r->d[7] & 0xFFFFu) - 1u);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    /* 0x00AA70  bne.b $aa7e */
    if (d7w == 0u) {
        /* 0x00AA72  subq.w #$1, d6 */
        d6w = (uint16_t)((r->d[6] & 0xFFFFu) - 1u);
        r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
        /* 0x00AA74  bmi.b $aace */
        if ((d6w & 0x8000u) != 0u) {
            /* 0x00AACE */
            return -1;
        }
        /* 0x00AA76  move.w #$3c, d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x003Cu;
        /* 0x00AA7A  jsr $ab0c(pc) */
        push_long(m, r, 0x0000AA7Eu);
        Kk_00AB0C(m, r);
    }

    /* 0x00AA7E  cmpi.w #$2, $1ffffe.l ; 0x00AA86  bne.b $aa8e */
    if (rd16(m, 0x001FFFFEu) == 0x0002u) {
        /* 0x00AA88  cmpi.w #$1e, d7 ; 0x00AA8C  ble.b $aada */
        if ((int16_t)(r->d[7] & 0xFFFFu) <= 0x001E) {
            /* 0x00AADA */
            return -1;
        }
    }

    /* 0x00AA8E  move.w #$1373, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x1373u;
    /* 0x00AA92  move.w #$ff, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x00FFu;
    /* 0x00AA96  move.w #$340, d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0340u;
    /* 0x00AA9A  jsr $3e3c.w */
    push_long(m, r, 0x0000AA9Eu);
    if (Kk_003E3C(m, r) < 0) return sprite_error(m, r);
    /* 0x00AA9E  movem.l d2, -(a7) */
    push_long(m, r, r->d[2]);
    /* 0x00AAA2  move.w #$133b, d0 ; 0x00AAA6  add.w d6, d0 */
    d0w = (uint16_t)(0x133Bu + (r->d[6] & 0xFFFFu));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x00AAA8  subi.w #$50, d2 */
    d2w = (uint16_t)((r->d[2] & 0xFFFFu) - 0x0050u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    /* 0x00AAAC  move.w #$ff, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x00FFu;
    /* 0x00AAB0  move.w #$340, d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0340u;
    /* 0x00AAB4  jsr $3e3c.w */
    push_long(m, r, 0x0000AAB8u);
    if (Kk_003E3C(m, r) < 0) return sprite_error(m, r);
    /* 0x00AAB8  movem.l (a7)+, d2 */
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x00AABC  jsr $aea2(pc) */
    push_long(m, r, 0x0000AAC0u);
    if (helper_00AEA2(m, r) != 0)
        return -1;
    /* 0x00AAC0  move.w #$1, -(a7) */
    push_word(m, r, 1u);
    /* 0x00AAC4  jsr $a86.w */
    push_long(m, r, 0x0000AAC8u);
    r->pc = 0x000A86u;
    return 0;

L_00AAC8:
    /* 0x00AAC8  addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x00AACA  bra.w $aa38 */
    goto L_00AA38;
}
