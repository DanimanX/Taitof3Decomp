/* ROM 0x131EEE: tick the delay counter word at A5+0x34E8; while it is still
 * positive, tail-jump into Ea_131F88. On expiry, reload it from the word table
 * at 0x131FFE, fetch the matching pair word from the table at 0x132082, split
 * it into two sprite/scroll band words and store them (ascending at
 * 0x628630/0x628230, or descending at 0x6287D0/0x6283D0 when the flag word at
 * A5-0x7EC2 is non-zero), then advance the index at A5+0x34EC. */
#include "ea_auto.h"

int Ea_131EEE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0];
    uint16_t c, res, v1, v2, nflag, vflag;
    int32_t idx;

    /* 0x131EEE subq.w #1,$34e8(a5) ; 0x131EF2 bgt.w $131f88
     * bgt = !Z && (N == V), with N/V taken from the word subtraction. */
    c = rd16(m, a5 + 0x34E8u);
    res = (uint16_t)(c - 1u);
    nflag = (uint16_t)(res & 0x8000u);
    vflag = (uint16_t)(((c ^ 0x0001u) & (c ^ res)) & 0x8000u);
    wr16(m, a5 + 0x34E8u, res);
    if (res != 0u && ((nflag != 0u) == (vflag != 0u))) {
        /* The ROM branches straight into 0x131F88 with the caller's return
         * address still on the stack: a tail jump, not a call, so no return
         * address is pushed here.  Ea_131F88 pops it and we are done. */
        (void)Ea_131F88(m, r);
        return 0;
    }

    /* 0x131EF6 move.w $34ec(a5),d0  (.w: only the low word changes) */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a5 + 0x34ECu);
    idx = (int32_t)(int16_t)(d0 & 0xFFFFu);

    /* 0x131EFA move.w $102(pc,d0.w*2),$34e8(a5) ; 0x131F02 nop ; 0x131F04 bmi $131f86
     * full-format indexed EA: base = first extension word 0x131EFC, +0x102 =
     * 0x131FFE; move.w to memory sets N from the reloaded word. */
    v1 = rd16(m, 0x131FFEu + (uint32_t)(idx * 2));
    wr16(m, a5 + 0x34E8u, v1);
    r->d[0] = d0;                                  /* low word holds the index */
    if ((v1 & 0x8000u) != 0u) {                    /* bmi $131f86 = plain rts */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x131F08 move.w $178(pc,d0.w*2),d2 ; 0x131F0E nop
     * base = first extension word 0x131F0A, +0x178 = 0x132082. */
    v2 = rd16(m, 0x132082u + (uint32_t)(idx * 2));
    d2 = (d2 & 0xFFFF0000u) | (uint32_t)v2;

    /* 0x131F10 move.w d2,d3 ; 0x131F12 andi.w #$ff00,d2 ;
     * 0x131F16 andi.w #$ff,d3 ; 0x131F1A ori.w #$80,d2 */
    d3 = (d3 & 0xFFFF0000u) | (d2 & 0xFFFFu);
    d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)((d2 & 0xFF00u) | 0x0080u);
    d3 = (d3 & 0xFFFF0000u) | (uint32_t)(d3 & 0x00FFu);

    /* 0x131F1E tst.w -$7ec2(a5) ; 0x131F22 bne.w $131f3c */
    if (rd16(m, a5 - 0x7EC2u) == 0u) {
        /* 0x131F26 lea.l $628630,a0 ; 0x131F2C move.w #$0,d0 ;
         * 0x131F30 move.w d2,d1 ;
         * 0x131F32 move.w d1,(a0)+ ; 0x131F34 dbra d0,$131f32
         * (d0.w = 0 -> the dbra loop body runs exactly once) */
        a0 = 0x628630u;
        d0 = d0 & 0xFFFF0000u;
        d1 = (d1 & 0xFFFF0000u) | (d2 & 0xFFFFu);
        wr16(m, a0, (uint16_t)(d1 & 0xFFFFu));
        a0 += 2u;
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;         /* dbra leaves d0.w = -1 */
    } else {
        /* 0x131F3C lea.l $6287d0,a0 ; 0x131F42 move.w #$0,d0 ;
         * 0x131F46 move.w d2,d1 ; 0x131F48 move.w d1,-(a0) ;
         * 0x131F4A dbra d0,$131f48 (one pass) */
        a0 = 0x6287D0u;
        d0 = d0 & 0xFFFF0000u;
        d1 = (d1 & 0xFFFF0000u) | (d2 & 0xFFFFu);
        a0 -= 2u;
        wr16(m, a0, (uint16_t)(d1 & 0xFFFFu));
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;
    }

    /* 0x131F4E tst.w -$7ec2(a5) ; 0x131F52 bne.w $131f6c */
    if (rd16(m, a5 - 0x7EC2u) == 0u) {
        /* 0x131F56 lea.l $628230,a0 ; 0x131F5C move.w #$0,d0 ;
         * 0x131F60 move.w d3,d1 ;
         * 0x131F62 move.w d1,(a0)+ ; 0x131F64 dbra d0,$131f62 (one pass) */
        a0 = 0x628230u;
        d0 = d0 & 0xFFFF0000u;
        d1 = (d1 & 0xFFFF0000u) | (d3 & 0xFFFFu);
        wr16(m, a0, (uint16_t)(d1 & 0xFFFFu));
        a0 += 2u;
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;
    } else {
        /* 0x131F6C lea.l $6283d0,a0 ; 0x131F72 move.w #$0,d0 ;
         * 0x131F76 move.w d3,d1 ; 0x131F78 move.w d1,-(a0) ;
         * 0x131F7A dbra d0,$131f78 (one pass) */
        a0 = 0x6283D0u;
        d0 = d0 & 0xFFFF0000u;
        d1 = (d1 & 0xFFFF0000u) | (d3 & 0xFFFFu);
        a0 -= 2u;
        wr16(m, a0, (uint16_t)(d1 & 0xFFFFu));
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;
    }

    /* 0x131F7E bsr.w $131f88 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] = sp;
    push_long(m, r, 0x131F82u);                    /* return address of the bsr */
    (void)Ea_131F88(m, r);

    /* 0x131F82 addq.w #$1,$34ec(a5) ; 0x131F86 rts */
    wr16(m, a5 + 0x34ECu, (uint16_t)(rd16(m, a5 + 0x34ECu) + 1u));
    r->a[7] = sp + 4u;                             /* the rts pops the caller's PC */
    return 0;
}
