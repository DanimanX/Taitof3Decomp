/* ROM 0x0611C8: write one of two 10-word display/CRTC register tables into Work RAM 0x4000D8..0x4000EA based on A5-0x7EC2. */
#include "pb_auto.h"

int Pb_0611C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x004000D8u;                      /* 0x0611CC lea.l $4000d8.l, a0 */

    push_long(m, r, r->a[0]);                       /* 0x0611C8 movem.l a0, -(a7) */

    if (rd16(m, a5 - 0x7EC2u) == 0u) {              /* 0x0611D2..0x0611D6 tst.w -$7ec2(a5) ; bne.w $61206 */
        static const uint16_t tbl0[10] = {
            0xF600u, 0xFF80u, 0xF700u, 0xF400u, 0xF800u,
            0xF400u, 0xF900u, 0xFF80u, 0x0029u, 0x0018u
        };
        for (int i = 0; i < 10; i++) {              /* 0x0611DA..0x061202 */
            wr16(m, a0, tbl0[i]);
            a0 += 2u;
        }
    } else {
        static const uint16_t tbl1[10] = {
            0xA600u, 0x8B80u, 0xA700u, 0x8000u, 0xA800u,
            0x8000u, 0xA900u, 0x8B80u, 0x009Eu, 0x0100u
        };
        for (int i = 0; i < 10; i++) {              /* 0x061206..0x06122A */
            wr16(m, a0, tbl1[i]);
            a0 += 2u;
        }
    }

    r->a[0] = rd32(m, r->a[7]);                     /* 0x06122E movem.l (a7)+, a0 */
    r->a[7] = sp + 4u;                              /* 0x061232 rts */
    return 0;
}
