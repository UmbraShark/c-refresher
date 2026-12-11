#include <stdint.h>
#include <stdio.h>
#include <assert.h>

/* Design decisions:
 * - Invalid fields (width 0, or a field that does not fit in 32 bits,
 *   i.e. pos + width > 32) are programming errors: assert.
 * - A value too large for the field is masked silently: only its low
 *   'width' bits are written, and the neighbouring bits are never touched.
 */

/* 'width' ones, moved to 'pos'. */
static uint32_t field_mask(uint32_t pos, uint32_t width)
{
    assert(width >= 1u && width <= 32u);
    assert(pos + width <= 32u);       /* also rules out pos >= 32 */

    uint32_t ones;
    if (width == 32u) {
        ones = 0xFFFFFFFFu;           /* 1u << 32 would be undefined */
    } else {
        ones = (1u << width) - 1u;
    }
    return ones << pos;               /* pos is 0 when width is 32 */
}

uint32_t set_field(uint32_t reg, uint32_t pos, uint32_t width, uint32_t value)
{
    uint32_t mask = field_mask(pos, width);
    reg &= ~mask;                     /* 1. clear the field         */
    reg |= (value << pos) & mask;     /* 2. write the new value      */
    return reg;
}

uint32_t get_field(uint32_t reg, uint32_t pos, uint32_t width)
{
    uint32_t mask = field_mask(pos, width);
    return (reg & mask) >> pos;
}

int main(void)
{
    /* field_mask */
    assert(field_mask(4u, 2u)  == 0x00000030u);   /* lesson example   */
    assert(field_mask(8u, 3u)  == 0x00000700u);   /* quiz question 2  */
    assert(field_mask(0u, 1u)  == 0x00000001u);
    assert(field_mask(31u, 1u) == 0x80000000u);
    assert(field_mask(0u, 32u) == 0xFFFFFFFFu);

    /* set_field: the old field value is cleared, the neighbours are kept */
    assert(set_field(0xFFFFFFFFu, 8u, 8u, 0x12u) == 0xFFFF12FFu);
    assert(set_field(0x000000FFu, 4u, 2u, 2u)    == 0x000000EFu);   /* lesson example */
    assert(set_field(0xFFFFFFFFu, 4u, 4u, 0u)    == 0xFFFFFF0Fu);   /* only the field becomes 0 */
    assert(set_field(0x00000000u, 4u, 4u, 0xFu)  == 0x000000F0u);   /* only the field becomes 1 */

    /* pos 0 */
    assert(set_field(0x00000000u, 0u, 4u, 0xAu)  == 0x0000000Au);
    assert(set_field(0xFFFFFFFFu, 0u, 4u, 0x0u)  == 0xFFFFFFF0u);
    assert(get_field(0x0000000Au, 0u, 4u)        == 0xAu);

    /* pos 31: the top bit */
    assert(set_field(0x00000000u, 31u, 1u, 1u)   == 0x80000000u);
    assert(set_field(0xFFFFFFFFu, 31u, 1u, 0u)   == 0x7FFFFFFFu);
    assert(get_field(0x80000000u, 31u, 1u)       == 1u);
    assert(get_field(0x7FFFFFFFu, 31u, 1u)       == 0u);
    assert(set_field(0x00000000u, 28u, 4u, 0xCu) == 0xC0000000u);   /* field ending at bit 31 */
    assert(get_field(0xC0000000u, 28u, 4u)       == 0xCu);

    /* width 32: the whole register */
    assert(set_field(0xFFFFFFFFu, 0u, 32u, 0x12345678u) == 0x12345678u);
    assert(get_field(0x12345678u, 0u, 32u)              == 0x12345678u);

    /* value too large for the field: masked to its low bits */
    assert(set_field(0x00000000u, 4u, 2u, 5u)    == 0x00000010u);   /* 5 = 101b -> 01b */
    assert(set_field(0xFFFFFFFFu, 4u, 2u, 0xFFu) == 0xFFFFFFFFu);   /* extra bits never leak out */
    assert(set_field(0x00000000u, 0u, 4u, 0x1Fu) == 0x0000000Fu);

    /* get_field undoes set_field */
    assert(get_field(set_field(0xA5A5A5A5u, 12u, 5u, 0x13u), 12u, 5u) == 0x13u);
    assert(get_field(0xFFFF12FFu, 8u, 8u) == 0x12u);
    assert(get_field(0xA5u, 4u, 2u)       == 0x2u);                 /* quiz question 5 */

    printf("All tests passed\n");
    return 0;
}
