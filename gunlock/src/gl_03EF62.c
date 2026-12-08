/* ROM 0x03EF62: arm one object's flight handler (0x03EFB0), seed its forward
   velocity from the sin table and bump the height byte A4+0x6E. */
#include "gl_auto.h"

/* ROM 0x009E5E: cosine table lookup, 256 words at 0x9F76, sign-extended. */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);

    r->a[0] = 0x00009F76u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03EF62 */
int Gl_03EF62(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03EF62 st.b $d4(a4) */
    wr8(m, r->a[4] + 0xD4u, 0xFFu);
    /* 0x03EF66 clr.l $18(a4) */
    wr32(m, r->a[4] + 0x18u, 0u);
    /* 0x03EF6A move.l #$3efb0,$4(a4) */
    wr32(m, r->a[4] + 0x04u, 0x0003EFB0u);
    /* 0x03EF72 move.l $10(a4),d1 ; 0x03EF76 move.l d1,$a8(a4) */
    r->d[1] = rd32(m, r->a[4] + 0x10u);
    wr32(m, r->a[4] + 0xA8u, r->d[1]);
    /* 0x03EF7A move.w $d6(a4),d0 ; 0x03EF7E add.w $8a(a4),d0 ; 0x03EF82 andi.w #$7,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[4] + 0xD6u);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[4] + 0x8Au));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x7u);
    /* 0x03EF86 move.w $3ef52(pc,d0.w),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | rd16(m, 0x0003EF52u + (uint32_t)(uint16_t)r->d[0] * 2u);
    /* 0x03EF8A move.w d0,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0];
    /* 0x03EF8C jsr $9e5e.l */
    push_long(m, r, 0x0003EF92u);
    sGl_009E5E(m, r);
    /* 0x03EF92 asr.l #$6,d0 ; 0x03EF94 move.l d0,$18(a4) */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);
    wr32(m, r->a[4] + 0x18u, r->d[0]);
    /* 0x03EF98 move.w $26(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[4] + 0x26u);
    /* 0x03EF9C cmpi.w #$ffa8,d0 ; 0x03EFA0 ble.b $3efb0 */
    if ((int16_t)r->d[0] <= (int16_t)0xFFA8) {
        return Gl_03EFB0(m, r);                     /* 0x03EFB0 */
    }
    /* 0x03EFA2 addi.w #$58,d0 ; 0x03EFA6 asr.w #$4,d0 ; 0x03EFA8 andi.w #$f,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x58u);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint16_t)(int16_t)((int16_t)(uint16_t)r->d[0] >> 4);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0xFu);
    /* 0x03EFAC move.b d0,$6e(a4) */
    wr8(m, r->a[4] + 0x6Eu, (uint8_t)r->d[0]);

    /* falls through into 0x03EFB0 */
    return Gl_03EFB0(m, r);
}
