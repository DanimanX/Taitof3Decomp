/* ROM 0x04ED9A: the glide 0x04ED46 of the bird is over (branch from 0x04ED5A): take a random bit from its position and go on with 0x04EDA8 */
#include "kk_auto.h"

int Kk_04ED9A(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x6u));               /* 0x04ED9A move.w $6(a2),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0007u)); /* 0x04ED9E andi.w #$7,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0xAu));               /* 0x04EDA2 move.w $a(a2),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(((uint8_t)r->d[0] << (r->d[1] & 7u)) | ((uint8_t)r->d[0] >> ((8u - (r->d[1] & 7u)) & 7u))); /* 0x04EDA6 rol.b d1,d0 */
    return Kk_04EDA8(m, r);                                             /* falls into 0x04EDA8 */
}
