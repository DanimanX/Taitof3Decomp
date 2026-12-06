/* ROM 0x01C0B6: state 2 (and the bit-0 sub-state) of the enemy state reaction
 * 0x01C056: restart script 1 (0x01BE54) and either refresh the walk script
 * (0x018554) when +0x50 is set or take action 1 (0x01B308); with bit 1 clear
 * and bit 0 set, action 3 then action 4. Then rejoin the epilogue 0x01C118. */
#include "bb_auto.h"

/* 0x018554 jsr with the d0/a0 frame the callee saves and restores. */
static void walk_script(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv0 = r->d[0], sva0 = r->a[0];

    push_long(m, r, 0x0001C114u);              /* 0x01C10E jsr 0x018554 */
    Bb_018554_walk(m, r);
    r->d[0] = sv0;                             /* 0x01858A movem.l (a7)+,d0/a0 */
    r->a[0] = sva0;
}

static int call_action(const f3mem_t *m, f3regs_t *r, uint32_t obj, uint16_t code, uint32_t ret)
{
    r->a[7] -= 4u; wr32(m, r->a[7], obj);      /* pea (aN) */
    r->a[7] -= 2u; wr16(m, r->a[7], code);     /* move.w #code,-(a7) */
    push_long(m, r, ret);
    if (Bb_01B308(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* adda.w #6,a7 */
    return 0;
}

static int call_script(const f3mem_t *m, f3regs_t *r, uint32_t obj, uint16_t code, uint32_t ret)
{
    r->a[7] -= 4u; wr32(m, r->a[7], obj);      /* pea (aN) */
    r->a[7] -= 2u; wr16(m, r->a[7], code);     /* move.w #code,-(a7) */
    push_long(m, r, ret);
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* adda.w #6,a7 */
    return 0;
}

int Bb_01C0B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t flags = rd8(m, a6 + 2u);

    if (flags & 0x02u) {                       /* 0x01C0B6 btst #1,$2(a6) ; 0x01C0BC beq 0x01C0E6 */
        if (call_script(m, r, a6, 1u, 0x0001C0CAu) < 0) /* 0x01C0C0-0x01C0CA */
            return -1;
        if (rd8(m, a6 + 0x50u) != 0u)          /* 0x01C0CE tst.b $50(a6) ; 0x01C0D2 bne 0x01C10E */
            walk_script(m, r);
        else if (call_action(m, r, r->a[0], 1u, 0x0001C0E0u) < 0) /* 0x01C0D4-0x01C0E0 */
            return -1;
    } else if (flags & 0x01u) {                /* 0x01C0E6 btst #0,$2(a6) ; 0x01C0EC beq 0x01C118 */
        if (call_script(m, r, a6, 3u, 0x0001C0F8u) < 0) /* 0x01C0EE-0x01C0F8 */
            return -1;
        if (call_action(m, r, r->a[0], 4u, 0x0001C108u) < 0) /* 0x01C0FC-0x01C108 */
            return -1;
    }
    return 0;                                  /* 0x01C0E4 / 0x01C10C bra.w 0x01C118 */
}
