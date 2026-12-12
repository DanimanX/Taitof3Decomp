     /* ROM 0x03B3C0: set two pointers at A4+0x60 and A4+0x64, then branch to 0x03B450 */
     #include "gl_auto.h"

     int Gl_03B3C0(const f3mem_t *m, f3regs_t *r)
     {
         /* 0x03B3C0 */
         wr32(m, r->a[4] + 0x60, 0x0003B9F1);
         /* 0x03B3C8 */
         wr32(m, r->a[4] + 0x64, 0x000C4D38);
         /* 0x03B3D0 */
         return Gl_03B450(m, r);
     }
     