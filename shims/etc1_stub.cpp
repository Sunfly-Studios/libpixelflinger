#include <ETC1/etc1.h>
#include <string.h>
// stub_etc1_encoded_size_calculation
extern "C" etc1_uint32 etc1_get_encoded_data_size(etc1_uint32 width, etc1_uint32 height) {
    return (((width + 3) & ~3) * ((height + 3) & ~3)) >> 1;
}
// stub_etc1_image_decoder
extern "C" int etc1_decode_image(const etc1_byte* pIn, etc1_byte* pOut, etc1_uint32 width, etc1_uint32 height, etc1_uint32 pixelSize, etc1_uint32 stride) {
    (void)pIn;
    (void)width;
    (void)pixelSize;
    if (pOut && stride > 0 && height > 0) {
        memset(pOut, 0, static_cast<size_t>(stride) * height);
    }
    return 0;
}