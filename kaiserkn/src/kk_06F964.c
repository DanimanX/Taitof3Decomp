/* ROM 0x06F964: queue a palette rotation at 0x443104 every two frames. */
#include "kk_auto.h"

/* ROM 0x002C92: save A0/A1 below the return address and find a free command slot. */
static int find_slot(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = rd32(m, r->a[7]);                                  /* 0x002C92 */
    r->a[7] += 4u;
    push_long(m, r, r->a[1]);                                    /* 0x002C94 movem.l */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);                                    /* 0x002C98 */
    r->a[0] = r->a[5] - 0x28Cu;                                  /* 0x002C9A */
    r->d[1] = 15u;                                               /* 0x002C9E */
    while (rd32(m, r->a[0])) {                                   /* 0x002CA0..0x002CA2 */
        r->a[0] += 0x12u;                                        /* 0x002CA4 */
        r->d[1] = (uint16_t)(r->d[1] - 1u);                      /* 0x002CA8 dbra */
        if (r->d[1] == 0xFFFFu) break;
    }
    r->a[7] += 4u;                                               /* 0x002CAC rts */
    return r->d[1] != 0xFFFFu;
}

/* ROM 0x002D2C: queue handler 0x002DF6 if a command slot is available. */
static int queue_rotation(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x002D30u);                                  /* 0x002D2C */
    if (!find_slot(m, r)) {                                      /* 0x002D30 */
        r->a[0] = rd32(m, r->a[7]);                              /* 0x002C8C movem.l */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 12u;                                          /* 0x002C8C..0x002C90 */
        return 0;
    }
    r->a[1] = 0x002DF6u;                                         /* 0x002D34 */
    return Kk_002D38(m, r);                                      /* 0x002D38 fall through */
}

int Kk_06F964(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x06F964u: goto L_06F964;
    case 0x06F96Cu: goto L_06F96C;
    default: return -1;
    }

L_06F96C:
    r->a[7] += 2u;                                               /* 0x06F96C */
    r->a[1] = 0x443104u;                                         /* 0x06F96E */
    r->d[0] = 13u;                                               /* 0x06F974 */
    push_long(m, r, 0x06F97Au);                                  /* 0x06F976 */
    if (queue_rotation(m, r) < 0) return -1;
    /* 0x06F97A bra.b $6f964 */
L_06F964:
    push_word(m, r, 2u);                                         /* 0x06F964 */
    push_long(m, r, 0x06F96Cu);                                  /* 0x06F968 */
    r->pc = 0x000A86u;
    return 0;
}
