/* ROM 0x091F90: enqueue two 16-color palette fade-ins (0x82C34 at slot 0x1A9, 0x843F4 at slot 0x1AB, shift 7) via 0x002FF4 and set state (a6) to 0x00091FD0. */
#include "pb_auto.h"

/* partial 0x002FF4 (not counted): link A6 frame and enter Pb_002FF8. */
static int sub_002FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6_frame = r->a[7] - 4u;

    wr32(m, a6_frame, r->a[6]);                     /* link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = a6_frame;
    return Pb_002FF8(m, r);
}

int Pb_091F90(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x0010u);                       /* 0x091F90 move.w #$10, -(a7) */
    push_word(m, r, 0x0007u);                       /* 0x091F94 move.w #$7, -(a7) */
    push_word(m, r, 0x01A9u);                       /* 0x091F98 move.w #$1a9, -(a7) */
    push_long(m, r, 0x00082C34u);                   /* 0x091F9C move.l #$82c34, -(a7) */
    push_long(m, r, 0x00091FA8u);                   /* 0x091FA2 jsr $2ff4.l */
    if ((rc = sub_002FF4(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 0x0Au;                               /* 0x091FA8 lea.l $a(a7), a7 */

    push_word(m, r, 0x0010u);                       /* 0x091FAC move.w #$10, -(a7) */
    push_word(m, r, 0x0007u);                       /* 0x091FB0 move.w #$7, -(a7) */
    push_word(m, r, 0x01ABu);                       /* 0x091FB4 move.w #$1ab, -(a7) */
    push_long(m, r, 0x000843F4u);                   /* 0x091FB8 move.l #$843f4, -(a7) */
    push_long(m, r, 0x00091FC4u);                   /* 0x091FBE jsr $2ff4.l */
    if ((rc = sub_002FF4(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 0x0Au;                               /* 0x091FC4 lea.l $a(a7), a7 */

    wr32(m, r->a[6], 0x00091FD0u);                  /* 0x091FC8 move.l #$91fd0, (a6) */
    r->a[7] += 4u;                                  /* 0x091FCE rts */
    return 0;
}
