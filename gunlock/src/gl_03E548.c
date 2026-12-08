/* ROM 0x03E548: state entry - if the counter at A4+0x26 has reached 0x20, latch
 * A4+0x1C into A4+0x64, point the state vector at 0x03E590 and fall into it;
 * otherwise continue at 0x03E572 (inside 0x03E562, not modelled). */
#include "gl_auto.h"

static int s03E590(const f3mem_t *m, f3regs_t *r);
static void s009E5E(const f3mem_t *m, f3regs_t *r);
static int s03E572(const f3mem_t *m, f3regs_t *r);

int Gl_03E548(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x03E548 cmpi.w #$20,$26(a4) ; 0x03E54E bmi.b $3e572 */
    if ((int16_t)rd16(m, a4 + 0x0026u) < (int16_t)0x0020)
        return s03E572(m, r);                      /* 0x03E572 sub-entry (inside 0x03E562) */

    /* 0x03E550 move.l $1c(a4),d0 ; 0x03E554 move.l d0,$64(a4) */
    r->d[0] = rd32(m, a4 + 0x001Cu);
    wr32(m, a4 + 0x0064u, r->d[0]);
    /* 0x03E558 move.l #$3e590,$4(a4) ; 0x03E560 bra.b $3e590 */
    wr32(m, a4 + 0x0004u, 0x0003E590u);
    return s03E590(m, r);                          /* tail jump */
}

static int s03E590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d2;

    /* 0x03E590 cmpi.l #$7f00,$10(a4) ; 0x03E598 bhi.b $3e5b0 */
    if (rd32(m, a4 + 0x0010u) > 0x00007F00u) {
        /* 0x03E5B0 tst.b $d0(a4) ; 0x03E5B4 beq.b $3e5ba ; 0x03E5B6 st.b $d1(a4) */
        if (rd8(m, a4 + 0x00D0u) != 0u)
            wr8(m, a4 + 0x00D1u, 0xFFu);
        /* 0x03E5BA moveq #$0,d0 ; 0x03E5BC move.b $6e(a4),d0 ; 0x03E5C0 addq.b #$1,d0 ;
         * 0x03E5C2 move.b d0,$6e(a4) ; 0x03E5C6 move.b d0,d1 */
        d0 = 0u;
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a4 + 0x006Eu);
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 + 1u);
        wr8(m, a4 + 0x006Eu, (uint8_t)d0);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)d0;
        /* 0x03E5C8 jsr $9e5e.l */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)d0;
        push_long(m, r, 0x03E5CEu);
        s009E5E(m, r);
        /* 0x03E5CE asl.l #$1,d0 ; 0x03E5D0 addi.l #$8000,d0 */
        r->d[0] = (r->d[0] << 1);
        r->d[0] = r->d[0] + 0x00008000u;
        /* 0x03E5D6 move.l $10(a4),d2 ; 0x03E5DA move.l d0,$10(a4) ;
         * 0x03E5DE sub.l d2,d0 ; 0x03E5E0 move.l d0,$20(a4) */
        d2 = rd32(m, a4 + 0x0010u);
        wr32(m, a4 + 0x0010u, r->d[0]);
        d0 = r->d[0] - d2;
        wr32(m, a4 + 0x0020u, d0);
        r->d[0] = d0;
        /* 0x03E5E4 move.l $64(a4),d2 */
        d2 = rd32(m, a4 + 0x0064u);
        r->d[2] = d2;
        /* 0x03E5E8 move.b d1,d0 ; 0x03E5EA jsr $9e5e.l */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1];
        push_long(m, r, 0x03E5F0u);
        s009E5E(m, r);
        /* 0x03E5F0 asr.l #$8,d0 ; 0x03E5F2 muls.w d2,d0 ; 0x03E5F4 asr.l #$6,d0 */
        d0 = (uint32_t)((int32_t)r->d[0] >> 8);
        d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * (int32_t)(int16_t)(uint16_t)d2);
        d0 = (uint32_t)((int32_t)d0 >> 6);
        /* 0x03E5F6 move.l d0,$1c(a4) ; 0x03E5FA add.l d0,$c(a4) */
        r->d[0] = d0;
        wr32(m, a4 + 0x001Cu, d0);
        wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + d0);
        /* 0x03E5FE move.l $18(a4),d0 ; 0x03E602 add.l d0,$8(a4) */
        r->d[0] = rd32(m, a4 + 0x0018u);
        wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + r->d[0]);
        /* 0x03E606 jmp $3f436(pc) */
        return Gl_03F436(m, r);
    }

    /* 0x03E59A sf.b $d2(a4) ; 0x03E59E subi.w #$40,$46(a4) ;
     * 0x03E5A4 move.l #$3e68a,$4(a4) ; 0x03E5AC jmp $3e68a(pc) */
    wr8(m, a4 + 0x00D2u, 0u);
    wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) - 0x0040u));
    wr32(m, a4 + 0x0004u, 0x0003E68Au);
    return Gl_03E68A(m, r);
}

/* 0x009E5E: D0 = sign-extended word of the sine table at 0x9F76 indexed by D0&0xFF;
 * A0 is left pointing at the table. */
static void s009E5E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E5E lea.l $9f76(pc),a0 ; 0x009E62 andi.w #$ff,d0 ;
     * 0x009E66 move.w (a0,d0.w*2),d0 ; 0x009E6A ext.l d0 */
    r->a[0] = 0x00009F76u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x00FFu);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009F76u +
                                               (uint32_t)(r->d[0] & 0xFFu) * 2u);
    r->a[7] += 4u;                                 /* 0x009E6C rts */
}

/* 0x03E572: the "not yet" tail of 0x03E548 (a sub-entry inside 0x03E562): flag the
 * side byte, advance A4+0x08/A4+0x0C by the velocities at A4+0x18/A4+0x1C and hand
 * off to 0x03F344. */
static int s03E572(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x03E572 tst.b $d0(a4) ; 0x03E576 beq.b $3e57c ; 0x03E578 st.b $d1(a4) */
    if (rd8(m, a4 + 0x00D0u) != 0u)
        wr8(m, a4 + 0x00D1u, 0xFFu);
    /* 0x03E57C move.l $18(a4),d0 ; 0x03E580 add.l d0,$8(a4) */
    r->d[0] = rd32(m, a4 + 0x0018u);
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + r->d[0]);
    /* 0x03E584 move.l $1c(a4),d0 ; 0x03E588 add.l d0,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x001Cu);
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + r->d[0]);
    /* 0x03E58C jmp $3f344(pc) */
    return Gl_03F344(m, r);
}
