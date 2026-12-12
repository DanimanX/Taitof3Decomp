/* ROM 0x0A95F6: Configure video controls and queue a palette before yielding. */
#include "gl_auto.h"

int Gl_0A95F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t b = r->a[5];
    wr16(m, b-0x7F18, 0x700B);                         /* 0x0A95F6 */
    wr16(m, b-0x7F1A, 0x7008);                         /* 0x0A95FC */
    wr16(m, b-0x7F1C, 0xB005);                         /* 0x0A9602 */
    wr16(m, b-0x7F1E, 0x7002);                         /* 0x0A9608 */
    wr16(m, b-0x7F20, 0x47AE);                         /* 0x0A960E */
    push_long(m, r, 0x0A961Au);                        /* 0x0A9614 */
    if (Gl_013474(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x2204);              /* 0x0A961A */
    r->d[1] = set_word(r->d[1], 30);                  /* 0x0A961E */
    r->a[0] = 0xAA104;                                /* 0x0A9622 */
    push_long(m, r, 0x0A962Eu);                        /* 0x0A9628 */
    if (Gl_002C50(m, r) < 0) return -1;
    push_word(m, r, 1);                                /* 0x0A962E */
    push_long(m, r, 0x0A9638u);                        /* 0x0A9632 */
    return Gl_0014F2(m, r);
}
