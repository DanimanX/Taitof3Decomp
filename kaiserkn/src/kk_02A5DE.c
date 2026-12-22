/* ROM 0x02A5DE: print the debug status and overwrite disabled fields. */
#include "kk_auto.h"



/* ROM 0x0022B2: write inline NUL-terminated string at (SP) backward into -(A0) with high byte D6[15:8], then advance return PC. */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7),a1 */
    uint32_t a0 = r->a[0];
    uint32_t d6 = r->d[6];
    uint32_t next_pc;

    for (;;) {
        uint8_t ch = rd8(m, a1);                                   /* 0x0022B4 move.b (a1)+,d6 */
        a1 += 1u;
        d6 = (d6 & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                            /* 0x0022B6 beq.b $22bc */
            break;
        }
        a0 -= 2u;                                                  /* 0x0022B8 move.w d6,-(a0) */
        wr16(m, a0, (uint16_t)d6);
    }

    next_pc = (a1 + 1u) & ~1u;                                     /* 0x0022BC..0x0022C2 exg d6,a1 ; addq.l #1,d6 ; bclr #0,d6 */
    wr32(m, r->a[7], next_pc);                                     /* 0x0022C4 move.l d6,(a7) */
    r->a[0] = a0;
    r->a[1] = next_pc;                                             /* 0x0022C6 exg d6,a1 */
    r->d[6] = d6;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
}

int Kk_02A5DE(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0002A5DAu)
        r->a[0] += (uint32_t)(int16_t)rd16(m,r->a[2]+0x114u); /* 0x02A5DA..0x02A5DC adda.w $114(a2),a0 including displacement */
    push_long(m,r,0x0002A5E2u);                         /* 0x02A5DE jsr $22b2 */
    /* DATA 0x02A5E2-0x02A5EF: inline status label and alignment after jsr $22b2. */
    sKk_0022B2(m,r);
    if (!rd8(m,r->a[2]+0x113u)) {                      /* 0x02A5F0 tst.b ; 0x02A5F4 bne */
        r->a[0]+=6u;                                    /* 0x02A5F6 lea 6(a0),a0 */
        push_long(m,r,0x0002A5FEu);                     /* 0x02A5FA jsr $22b2 */
        /* DATA 0x02A5FE-0x02A601: inline OFF string read by $22b2. */
        sKk_0022B2(m,r);
    }
    if (!rd8(m,r->a[2]+0x112u)) {                      /* 0x02A602 tst.b ; 0x02A606 bne */
        r->a[0]+=14u;                                   /* 0x02A608 lea 14(a0),a0 */
        push_long(m,r,0x0002A610u);                     /* 0x02A60C jsr $22b2 */
        /* DATA 0x02A610-0x02A613: inline OFF string read by $22b2. */
        sKk_0022B2(m,r);
    }
    r->d[6]=rd32(m,r->a[7]); r->a[7]+=4u;              /* 0x02A614 move.l (a7)+,d6 */
    r->pc=rd32(m,r->a[7]); r->a[7]+=4u;                /* 0x02A616 rts */
    return 0;
}
