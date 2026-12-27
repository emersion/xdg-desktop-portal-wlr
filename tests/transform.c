#undef NDEBUG
#include <assert.h>
#include "transform.h"

int main(void) {
	// Two rows of three pixels: ABC, DEF.
	const char *expected[] = {
		[WL_OUTPUT_TRANSFORM_NORMAL] = "ABCDEF",
		[WL_OUTPUT_TRANSFORM_90] = "DAEBFC",
		[WL_OUTPUT_TRANSFORM_180] = "FEDCBA",
		[WL_OUTPUT_TRANSFORM_270] = "CFBEAD",
		[WL_OUTPUT_TRANSFORM_FLIPPED] = "CBAFED",
		[WL_OUTPUT_TRANSFORM_FLIPPED_90] = "ADBECF",
		[WL_OUTPUT_TRANSFORM_FLIPPED_180] = "DEFABC",
		[WL_OUTPUT_TRANSFORM_FLIPPED_270] = "FCEBDA",
	};

	for (int bpp = 3; bpp <= 4; bpp++) {
		for (int invert = 0; invert <= 1; invert++) {
			uint8_t src[2][16] = {0}, dst[24];
			for (int i = 0; i < 6; i++) {
				memset(&src[(i / 3) ^ invert][i % 3 * bpp], 'A' + i, bpp);
			}
			for (int t = 0; t <= WL_OUTPUT_TRANSFORM_FLIPPED_270; t++) {
				transform_pixels(dst, &src[0][0], 3, 2, 16, bpp, t, invert);
				for (int i = 0; i < 6 * bpp; i++) {
					assert(dst[i] == expected[t][i / bpp]);
				}
			}
		}
	}
}
