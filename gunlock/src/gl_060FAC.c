/* ROM 0x060FAC: clamp the part column A4+0x17C at 0x69 (which retires the
 * whole group through 0x060EE8), then age the 8 slot timers at A4+0x160 and
 * fire sound 0x20 when the group ends. */
#include "gl_auto.h"

/* ROM 0x060EE8: same routine as gl_060EE8.c, inlined here because it is not in
 * gl_auto.h yet. */
static int Gl_060EE8_(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    if (rd8(m, r->a[5] - 0x34EFu) != 0u) {              /* 0x060EE8 */
        if (rd8(m, a4 + 0xF8u) != 0u) {                 /* 0x060F00 */
            r->a[7] = sp + 4u;
            return 0;
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x17Cu);
        r->d[0] = (r->d[0] & 0xFFFF0000u)
                  | (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0xA0u));
        if ((uint16_t)r->d[0] == 0u) {
            push_word(m, r, 0x004Fu);                   /* 0x060F12 */
            push_long(m, r, 0x060F1Cu);                 /* 0x060F16 */
            if (Gl_0B57D2(m, r) < 0) {
                return -1;
            }
            r->a[7] += 2u;
        }
    } else {
        wr8(m, a4 + 0xF8u, 0xFFu);                      /* 0x060EEE */
        push_word(m, r, 0x004Fu);                       /* 0x060EF2 */
        push_long(m, r, 0x060EFCu);                     /* 0x060EF6 */
        if (Gl_0B57D2(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;
        r->a[7] = sp + 4u;
        return 0;
    }
    return -1;                                          /* 0x060F1E.. 0x062460 not translated */
}

int Gl_060FAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a2;
    int d7;

    if (!(((uint16_t)rd16(m, a4 + 0x17Cu) - 0x69u) & 0x8000u)) { /* 0x060FAC cmpi.w #$69 ; bmi */
        wr16(m, a4 + 0xA0u, 0x0069u);                   /* 0x060FB4 move.w #$69,$a0(a4) */
        push_long(m, r, 0x060FBEu);                     /* 0x060FBA jsr 0x060EE8 */
        if (Gl_060EE8_(m, r) < 0) {
            return -1;
        }
    }
    if (rd8(m, a4 + 0xF8u) != 0u) {                     /* 0x060FBE tst.b $f8(a4) */
        r->a[7] = sp + 4u;                              /* 0x060FC4 rts */
        return 0;
    }
    /* 0x060FC6 */
    a2 = a4 + 0x160u;
    d7 = 7;                                             /* 0x060FCA moveq #7,d7 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 8u;             /* 0x060FCC moveq #8,d6 */
    for (;;) {
        if (rd8(m, r->a[5] - 0x34EFu) != 0u) {          /* 0x060FCE tst.b -$34ef(a5) */
            uint32_t a1 = a2 + 0x14u;                   /* 0x060FD4 lea $14(a2),a1 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a2 + 0x08u); /* 0x060FD8 */
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                      | (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0]); /* 0x060FDC add.w d0,d0 */
            r->d[0] &= 6u;                              /* 0x060FDE andi.l #$6,d0 */
            a1 += r->d[0];                              /* 0x060FE4 adda.l d0,a1 */
            if ((rd16(m, a1) & 0x8000u) != 0u) {        /* 0x060FE6 tst.w (a1) ; bpl */
                r->d[6] = (r->d[6] & 0xFFFF0000u)
                          | (uint16_t)((uint16_t)r->d[6] - 1u); /* 0x060FEA subq.w #1,d6 */
            } else if (rd16(m, a2 + 0x1Cu) == 0x0068u) { /* 0x060FEE cmpi.w #$68,$1c(a2) */
                wr16(m, a2 + 0x0Eu, 2u);                /* 0x060FF6 move.w #$2,$e(a2) */
            }
        }
        /* 0x060FFC */
        if (!(((uint16_t)rd16(m, a2 + 0x1Cu) - 0x68u) & 0x8000u)) { /* 0x060FFC cmpi.w #$68 ; bmi */
            wr16(m, a2 + 0x1Cu, (uint16_t)(rd16(m, a2 + 0x1Cu) - 1u)); /* 0x061004 subq.w #1 */
        }
        a2 += 0x20u;                                    /* 0x061008 adda.l #$20,a2 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(d7 - 1); /* 0x06100E dbra d7 */
        d7 = (int)(uint16_t)r->d[7];
        if ((uint16_t)r->d[7] == 0xFFFFu) {
            break;
        }
    }
    /* 0x061012 */
    if ((uint16_t)r->d[6] == 0u) {                      /* 0x061012 tst.w d6 ; beq */
        r->a[7] = sp + 4u;                              /* 0x061030 rts */
        return 0;
    }
    if (rd16(m, a4 + 0x17Cu) != 0x0068u) {              /* 0x061016 cmpi.w #$68,$17c(a4) */
        r->a[7] = sp + 4u;                              /* 0x061030 rts */
        return 0;
    }
    if (rd8(m, r->a[5] - 0x34EFu) == 0u) {              /* 0x06101E tst.b -$34ef(a5) */
        r->a[7] = sp + 4u;
        return 0;
    }
    /* 0x061024 move.w #$20,-(a7) ; jsr 0x0B562A -- not translated */
    return -1;
}
