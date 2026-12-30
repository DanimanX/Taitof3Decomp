/* ROM 0x08BDB8: if dirty flag bit for layer arg0(SP+4) in A5+0x2E18 is set,
 * clear it and set bits [12:4] (bfins {19:9}) to 0x100 on tilemap words arg1..arg2. */
#include "pb_auto.h"

/* ROM 0x08BA40: map layer index D0.w & 3 to dirty-bit index long in D0. */
static int sub_08BA40(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)(r->d[0] & 3u);         /* 0x08BA40 andi.w #$3,d0 */
    r->d[0] = rd32(m, 0x08BA4Eu + (uint32_t)d0 * 4u); /* 0x08BA44 move.l $8ba4e(pc,d0.w*4),d0 */
    r->a[7] += 4u;                                  /* 0x08BA4C rts */
    return 0;
}

/* ROM 0x08BB36: compute tilemap base address A0 for layer D0.w & 7 at word
 * offset D1.w plus scroll/row base A5-0x626. */
static int sub_08BB36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(r->d[0] & 7u);         /* 0x08BB36 andi.w #$7,d0 */
    uint32_t a0 = rd32(m, 0x08BB4Cu + (uint32_t)d0 * 4u); /* 0x08BB3A movea.l $8bb4c(pc,d0.w*4),a0 */
    int16_t d1 = (int16_t)(r->d[1] & 0xFFFFu);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x08BB42 adda.w -$626(a5),a0 */
    a0 += (uint32_t)(int32_t)d1;                    /* 0x08BB46 adda.w d1,a0 */
    a0 += (uint32_t)(int32_t)d1;                    /* 0x08BB48 adda.w d1,a0 */
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08BB4A rts */
    return 0;
}

int Pb_08BDB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x08BDB8 link.w a6,#$0 */
    uint32_t save_sp = a6_frame - 16u;
    uint16_t arg0, arg1, arg2;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                              /* 0x08BDBC movem.l d0-d2/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    arg0 = rd16(m, a6_frame + 8u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | arg0;       /* 0x08BDC0 move.w $8(a6),d0 */
    push_long(m, r, 0x08BDC8u);                     /* 0x08BDC4 bsr.w $8ba40 */
    sub_08BA40(m, r);

    r->a[7] -= 12u;                                 /* 0x08BDC8 movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    r->a[0] = a5 + 0x2E18u;                         /* 0x08BDCC lea.l $2e18(a5),a0 */
    {
        uint16_t d0 = (uint16_t)(r->d[0] & 0xFFFFu);
        uint16_t d1;
        uint8_t byte_val, mask;
        int dirty;

        push_word(m, r, d0);                        /* 0x08BDD0 move.w d0,-(a7) */
        d0 = rd16(m, r->a[7]);                      /* 0x08BDD2 move.w (a7)+,d0 */
        r->a[7] += 2u;
        d1 = (uint16_t)(d0 >> 3);                   /* 0x08BDD4..0x08BDD6 move.w d0,d1 ; lsr.w #$3,d1 */
        r->a[0] += (uint32_t)(int32_t)(int16_t)d1;  /* 0x08BDD8 adda.w d1,a0 */
        d0 &= 7u;                                   /* 0x08BDDA andi.w #$7,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

        byte_val = rd8(m, r->a[0]);                 /* 0x08BDDE bclr.b d0,(a0) */
        mask = (uint8_t)(1u << (d0 & 7u));
        dirty = (byte_val & mask) != 0u;
        wr8(m, r->a[0], (uint8_t)(byte_val & (uint8_t)~mask));

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x08BDE0 movem.l (a7)+,d0-d1/a0 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[0] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;

        if (dirty) {                                /* 0x08BDE4 beq.b $8be08 */
            uint16_t cnt;
            arg1 = rd16(m, a6_frame + 10u);
            arg2 = rd16(m, a6_frame + 12u);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | arg0; /* 0x08BDE6 move.w $8(a6),d0 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | arg1; /* 0x08BDEA move.w $a(a6),d1 */
            push_long(m, r, 0x08BDF2u);             /* 0x08BDEE bsr.w $8bb36 */
            sub_08BB36(m, r);

            cnt = (uint16_t)(arg2 - arg1);          /* 0x08BDF2..0x08BDF6 move.w $c(a6),d0 ; sub.w d1,d0 */
            for (;;) {                              /* 0x08BDF8..0x08BE04 */
                uint16_t d2 = rd16(m, r->a[0]);     /* 0x08BDFC move.w (a0),d2 */
                d2 = (uint16_t)((d2 & 0xE00Fu) | 0x1000u); /* 0x08BDFE bfins d1,d2{19:9} (d1=0x100) */
                wr16(m, r->a[0], d2);               /* 0x08BE02 move.w d2,(a0)+ */
                r->a[0] += 2u;
                if (cnt == 0u) {
                    break;
                }
                cnt--;
            }
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08BE08 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08BE0C unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08BE0E rts */
    return 0;
}
