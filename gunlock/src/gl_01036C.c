/* ROM 0x01036C: cooperative palette-fade task that walks the 0x0104CC table indexed by A5-0x4740, queuing palette rows via 0x002C50/0x002D74 and yielding via 0x0014F2. */
#include "gl_auto.h"

/* ROM 0x010450: yield every 8 tile-row batches via 0x0014F2. */
static int yield_batch_010450(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                  /* 0x010450 subq.w #$1, d7 */

    r->d[7] = set_word(r->d[7], d7w);
    if ((int16_t)d7w < 0) {                                             /* 0x010452 bpl.b $10462 */
        push_word(m, r, 1u);                                            /* 0x010454 move.w #$1, -(a7) */
        push_long(m, r, 0x0001045Eu);                                   /* 0x010458 jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x0001045Eu)
            return 1;
        r->a[7] += 2u;                                                  /* 0x01045E addq.l #$2, a7 */
        r->d[7] = 7u;                                                   /* 0x010460 moveq #$7, d7 */
    }
    r->a[7] += 4u;                                                      /* 0x010462 rts */
    return 0;
}

/* ROM 0x0103CC: stream palette-row commands from (A0) until 0xFFFF terminator. */
static int stream_pal_0103CC(const f3mem_t *m, f3regs_t *r)
{
    r->d[7] = 7u;                                                       /* 0x0103CC moveq #$7, d7 */

    while (rd16(m, r->a[0]) != 0xFFFFu) {                               /* 0x0103CE..0x0103D2 cmpi.w #$ffff, (a0) ; beq */
        uint32_t d0 = rd8(m, r->a[0]++);                                /* 0x0103D4..0x0103D6 moveq #0, d0 ; move.b (a0)+, d0 */
        uint16_t d0w = (uint16_t)((((uint16_t)d0 + 0x0100u) << 6) + 4u); /* 0x0103D8..0x0103DE */
        uint32_t d2 = rd8(m, r->a[0]++);                                /* 0x0103E0..0x0103E2 moveq #0, d2 ; move.b (a0)+, d2 */
        int rc;

        r->d[0] = set_word(d0, d0w);
        r->d[2] = d2;

        if ((uint8_t)d2 == 0xFFu) {                                     /* 0x0103E4..0x0103EE */
            r->d[1] = 0x0000000Eu;                                      /* 0x0103FC moveq #$e, d1 */
            push_long(m, r, 0x00010404u);                               /* 0x0103FE jsr $2c50.l */
            if (Gl_002C50(m, r) < 0)
                return -1;
            d0w = (uint16_t)((uint16_t)r->d[0] + 0x0040u);              /* 0x010404 addi.w #$40, d0 */
            r->d[0] = set_word(r->d[0], d0w);
            r->a[0] += 0x1Eu;                                           /* 0x010408 lea.l $1e(a0), a0 */
            push_long(m, r, 0x00010412u);                               /* 0x01040C jsr $2c50.l */
            if (Gl_002C50(m, r) < 0)
                return -1;
            push_long(m, r, 0x00010416u);                               /* 0x010412 jsr $10450(pc) */
            rc = yield_batch_010450(m, r);
            if (rc != 0)
                return rc;
        } else {
            int (*pal_fn)(const f3mem_t *, f3regs_t *);
            uint16_t d6w;

            if ((uint8_t)d2 == 0u) {                                    /* 0x0103E4..0x0103EC */
                r->a[3] = 0x00002C50u;
                pal_fn = Gl_002C50;
            } else {                                                    /* 0x0103F4..0x0103FA */
                r->a[3] = 0x00002D74u;
                pal_fn = Gl_002D74;
            }

            r->d[1] = 0x0000000Eu;                                      /* 0x010418 moveq #$e, d1 */
            push_long(m, r, 0x0001041Cu);                               /* 0x01041A jsr (a3) */
            if (pal_fn(m, r) < 0)
                return -1;
            d0w = (uint16_t)((uint16_t)r->d[0] + 0x0040u);              /* 0x01041C addi.w #$40, d0 */
            r->d[0] = set_word(r->d[0], d0w);
            r->a[0] += 0x1Eu;                                           /* 0x010420 lea.l $1e(a0), a0 */
            push_long(m, r, 0x00010426u);                               /* 0x010424 jsr (a3) */
            if (pal_fn(m, r) < 0)
                return -1;
            push_long(m, r, 0x0001042Au);                               /* 0x010426 jsr $10450(pc) */
            rc = yield_batch_010450(m, r);
            if (rc != 0)
                return rc;

            d6w = 2u;                                                   /* 0x01042A moveq #$2, d6 */
            r->d[6] = 2u;
            for (;;) {
                d0w = (uint16_t)((uint16_t)r->d[0] + 0x0FC0u);          /* 0x01042C addi.w #$fc0, d0 */
                r->d[0] = set_word(r->d[0], d0w);
                r->a[0] -= 0x1Eu;                                       /* 0x010430 lea.l -$1e(a0), a0 */
                push_long(m, r, 0x00010436u);                           /* 0x010434 jsr (a3) */
                if (pal_fn(m, r) < 0)
                    return -1;
                d0w = (uint16_t)((uint16_t)r->d[0] + 0x0040u);          /* 0x010436 addi.w #$40, d0 */
                r->d[0] = set_word(r->d[0], d0w);
                r->a[0] += 0x1Eu;                                       /* 0x01043A lea.l $1e(a0), a0 */
                push_long(m, r, 0x00010440u);                           /* 0x01043E jsr (a3) */
                if (pal_fn(m, r) < 0)
                    return -1;
                push_long(m, r, 0x00010444u);                           /* 0x010440 jsr $10450(pc) */
                rc = yield_batch_010450(m, r);
                if (rc != 0)
                    return rc;
                d6w = (uint16_t)(d6w - 1u);                             /* 0x010444 dbra d6, $1042c */
                r->d[6] = set_word(r->d[6], d6w);
                if (d6w == 0xFFFFu)
                    break;
            }
        }
        r->a[0] += 0x1Eu;                                               /* 0x010448 lea.l $1e(a0), a0 */
    }

    r->a[7] += 4u;                                                      /* 0x01044E rts */
    return 0;
}

int Gl_01036C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = rd16(m, r->a[5] - 0x4740u);                          /* 0x01036C move.w -$4740(a5), d0 */
    int rc;

    r->d[0] = set_word(r->d[0], idx);
    r->a[0] = rd32(m, 0x000104CCu + (uint32_t)(int32_t)(int16_t)idx * 4u); /* 0x010370 movea.l $15a(pc, d0.w*4), a0 */

    push_long(m, r, 0x0001037Au);                                       /* 0x010376 jsr $103cc(pc) */
    rc = stream_pal_0103CC(m, r);
    if (rc < 0)
        return -1;
    if (rc > 0)
        return 0;

    push_word(m, r, 1u);                                                /* 0x01037A move.w #$1, -(a7) */
    push_long(m, r, 0x00010384u);                                       /* 0x01037E jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x00010384u)
        return 0;

    /* 0x010384..0x0103CC (no capture reaches it yet, not counted) */
    return -1;
}
