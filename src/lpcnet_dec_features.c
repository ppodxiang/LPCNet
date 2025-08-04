//
// lpcnet_dec_features.c — 解码 LPCNet 比特流为浮点特征
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lpcnet_private.h"

#define FRAME_BYTES 8  // 每帧压缩数据大小（LPCNet默认）

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s compressed.bin features.f32\n", argv[0]);
        return 1;
    }

    FILE *fin = fopen(argv[1], "rb");
    FILE *fout = fopen(argv[2], "wb");
    if (!fin || !fout) {
        perror("File error");
        return 1;
    }

    unsigned char buf[FRAME_BYTES];
    float features[4][NB_TOTAL_FEATURES];  // 每帧解出 4 个子帧
    float vq_mem[NB_BANDS] = {0};          // 解码上下文
    int total_frames = 0;

    while (fread(buf, 1, FRAME_BYTES, fin) == FRAME_BYTES) {
        decode_packet(features, vq_mem, buf);  // 解出4帧特征
        for (int i = 0; i < 4; i++) {
            fwrite(features[i], sizeof(float), NB_TOTAL_FEATURES, fout);
            total_frames++;
        }
    }

    fprintf(stderr, "Decoded %d feature frames to %s\n", total_frames, argv[2]);
    fclose(fin);
    fclose(fout);
    return 0;
}
