/* ROM 0x0ABFBA: send four fixed 0x2CCA "sprite/object command" packets for the
 * object at 0x0AC068 (word cmd, byte 0x1E, byte 4, then cmd 0x0E, byte 0x0E, byte 4). */
#include "gl_auto.h"

int Gl_0ABFBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    /* 0x0ABFBA move.w #$2384,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x2384u;
    /* 0x0ABFBE moveq #$1e,d1 */
    r->d[1] = 0x1Eu;
    /* 0x0ABFC0 moveq #$4,d2 */
    r->d[2] = 0x04u;
    /* 0x0ABFC2 lea.l $ac068.l,a0 */
    r->a[0] = 0x000AC068u;
    /* 0x0ABFC8 jsr $2cca.l */
    push_long(m, r, 0x0ABFCEu);
    Gl_002CCA(m, r);

    /* 0x0ABFCE move.w #$2404,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x2404u;
    /* 0x0ABFD2 moveq #$1e,d1 */
    r->d[1] = 0x1Eu;
    /* 0x0ABFD4 moveq #$4,d2 */
    r->d[2] = 0x04u;
    /* 0x0ABFD6 lea.l $ac068.l,a0 */
    r->a[0] = 0x000AC068u;
    /* 0x0ABFDC jsr $2cca.l */
    push_long(m, r, 0x0ABFE2u);
    Gl_002CCA(m, r);

    /* 0x0ABFE2 move.w #$2484,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x2484u;
    /* 0x0ABFE6 moveq #$1e,d1 */
    r->d[1] = 0x1Eu;
    /* 0x0ABFE8 moveq #$4,d2 */
    r->d[2] = 0x04u;
    /* 0x0ABFEA lea.l $ac068.l,a0 */
    r->a[0] = 0x000AC068u;
    /* 0x0ABFF0 jsr $2cca.l */
    push_long(m, r, 0x0ABFF6u);
    Gl_002CCA(m, r);

    /* 0x0ABFF6 move.w #$404,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0404u;
    /* 0x0ABFFA moveq #$e,d1 */
    r->d[1] = 0x0Eu;
    /* 0x0ABFFC moveq #$4,d2 */
    r->d[2] = 0x04u;
    /* 0x0ABFFE lea.l $ac068.l,a0 */
    r->a[0] = 0x000AC068u;
    /* 0x0AC004 jsr $2cca.l */
    push_long(m, r, 0x0AC00Au);
    Gl_002CCA(m, r);

    /* 0x0AC00A rts */
    r->a[7] = sp + 4u;
    return 0;
}
