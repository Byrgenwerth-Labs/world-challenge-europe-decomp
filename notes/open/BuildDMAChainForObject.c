// BuildDMAChainForObject (ko/stadium.c, 2156 bytes): 160 of 539 instructions differ
//
// OPEN: the first version is complete and has the calls and the texts of the original, but other registers over long stretches. It has not been
// worked on any further.
/*
================
BuildDMAChainForObject

Adds an object's triangles to the drawing commands and advances *ptr. The object must keep its data until the last draw.
Set scissor to 1 to clip every group or 2 to clip only when this stand is selected.
================
*/
static void BuildDMAChainForObject(ObjData *obj, int **ptr, short scissor, short tex_set, short aa, short stand_num, short net_points)
{
    int num;
    int j;
    int k;
    float *vertex;
    float *texUVorRGB;
    u_int *clamp;
    int nxyzs;
    int nuvs;
    int nrgbs;
    int drawprim;
    int tex_addr;
    int tex_w;
    int clut_base;
    int log_of_tex_w;
    int animate_us;
    int u;
    int store_net_points;

    if (tex_set == 0) {
        tex_addr = 0x1EF2;
        tex_w = 1024;
        clut_base = 0x1E00;
        log_of_tex_w = 10;
    } else {
        tex_addr = 0x3036;
        tex_w = 512;
        clut_base = 0x1E80;
        log_of_tex_w = 9;
    }

    for (num = 0; num < obj->blockNum; num++) {
        vertex = obj->vertexData[num];
        texUVorRGB = obj->uvorrgbData[num];
        clamp = (u_int *) obj->pTileData[num];

        // Set the drawing flags here. Each GIF tag supplies its own primitive type.
        store_net_points = 0;
        if (obj->blockInfo[num].paltype == -1) {
            drawprim = SCE_GS_SET_PRIM(0, 0, 0, 0, 0, 1, 0, 0, 0);
        } else if (obj->blockInfo[num].paltype > 0) {
            drawprim = SCE_GS_SET_PRIM(0, 0, 1, 0, 1, 0, 0, 0, 0);
            if (net_points) {
                store_net_points = 1;
            }
        } else if (aa) {
            drawprim = SCE_GS_SET_PRIM(0, 0, 1, 0, 0, 1, 0, 0, 0);
        } else {
            drawprim = SCE_GS_SET_PRIM(0, 0, 1, 0, 0, 0, 0, 0, 0);
        }

        ((sceDmaTag *) *ptr)->id = 0x10;
        ((sceDmaTag *) *ptr)->next = NULL;
        ((sceDmaTag *) *ptr)->qwc = 5;
        *ptr += 4;

        *(*ptr)++ = SCE_VIF1_SET_NOP(0);
        *(*ptr)++ = SCE_VIF1_SET_NOP(0);
        *(*ptr)++ = 0x11000000; // FLUSH
        *(*ptr)++ = SCE_VIF1_SET_DIRECT(4, 0);

        *(u_long *) *ptr = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 3);
        *ptr += 2;
        *(u_long *) *ptr = 0xE68; // CLAMP_1, TEX0_1, register and value
        *ptr += 2;

        // Animation 4 scrolls the texture by changing the coordinates of each vertex.
        animate_us = 0;
        if (obj->blockInfo[num].animation) {
            if (obj->blockInfo[num].animation == 4) {
                animate_us = 1;
            } else {
                if (NumTexAnims >= 32) {
                    printf("Run out of texture animations!\n");
                    exit(0);
                }

                TexAnimInfo[NumTexAnims].Ptr = (u_long *) (((u_int) *ptr & 0x0FFFFFFF) | 0x20000000);
                TexAnimInfo[NumTexAnims].AnimNumber = obj->blockInfo[num].animation - 1;
                NumTexAnims++;
            }
        }

        *(u_long *) *ptr = SCE_GS_SET_CLAMP(3, 3, clamp[0], clamp[1], clamp[2], clamp[3]);
        *ptr += 4;

        // The width is a multiple of 64 pixels. Its bit 6 goes in bit 14 of TEX0.
        if (obj->blockInfo[num].paltype == 1) {
            *(u_long *) *ptr = ((u_long) tex_w << 8) | SCE_GS_SET_TEX0(tex_addr, 0, SCE_GS_PSMT8, log_of_tex_w, 10, 1, 0,
                    clut_base + obj->blockInfo[num].palpos, SCE_GS_PSMCT32, 0, 0, 1);
        } else {
            *(u_long *) *ptr = ((u_long) tex_w << 8) | SCE_GS_SET_TEX0(tex_addr, 0, SCE_GS_PSMT8, log_of_tex_w, 10, 1, 0,
                    clut_base + obj->blockInfo[num].palpos, SCE_GS_PSMCT16, 0, 0, 1);
        }
        *ptr += 4;

        if (NumKValues >= 128) {
            printf("Run out of k values!\n");
            exit(0);
        }

        // Leave room for the texture's level of detail to be set before drawing.
        KValueInfo[NumKValues].Ptr = (u_long *) (((u_int) *ptr & 0x0FFFFFFF) | 0x20000000);
        KValueInfo[NumKValues].KValue = obj->blockInfo[num].k_value;
        NumKValues++;
        *ptr += 2;
        *(u_long *) *ptr = SCE_GS_TEX1_1;
        *ptr += 2;

        // Each group has up to 28 triangles, with three positions per triangle.
        for (j = 0; j < obj->blockInfo[num].vertexNum / 3; j += 28) {
            if (j + 28 > obj->blockInfo[num].vertexNum / 3) {
                k = obj->blockInfo[num].vertexNum / 3 % 28;
            } else {
                k = 28;
            }

            ((sceDmaTag *) *ptr)->id = 0x10;
            ((sceDmaTag *) *ptr)->next = NULL;
            ((sceDmaTag *) *ptr)->qwc = 4;
            *ptr += 4;

            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = 0x01000404; // STCYCL
            *(*ptr)++ = 0x6C028000; // UNPACK the two GIF tags

            // The first tag draws a clipped triangle as a fan. The second draws the whole group.
            if (scissor == 1) {
                *(u_long *) *ptr = SCE_GIF_SET_TAG(11, 1, 1, drawprim | 5, 0, 3);
            } else {
                *(u_long *) *ptr = 0;
                if (scissor == 2) {
                    if (NumScissorFlags >= 300) {
                        printf("Run out of scissor flags!\n");
                        exit(0);
                    }

                    ScissorFlagInfo[NumScissorFlags].Ptr = (u_long *) (((u_int) *ptr & 0x0FFFFFFF) | 0x20000000);
                    ScissorFlagInfo[NumScissorFlags].GifTag = SCE_GIF_SET_TAG(11, 1, 1, drawprim | 5, 0, 3);
                    ScissorFlagInfo[NumScissorFlags].StandNum = stand_num;
                    NumScissorFlags++;
                }
            }
            *ptr += 2;
            *(u_long *) *ptr = 0x512; // ST, RGBAQ, XYZ2
            *ptr += 2;
            *(u_long *) *ptr = SCE_GIF_SET_TAG(k * 3, 1, 1, drawprim | 3, 0, 3);
            *ptr += 2;
            *(u_long *) *ptr = 0x512;
            *ptr += 2;

            // Each transfer takes a whole number of quadwords.
            nxyzs = (k * 3 + 3) & 0xFFFC;
            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = 0x68008002 | (nxyzs << 16); // UNPACK V3-32

            ((sceDmaTag *) *ptr)->id = 0x30;
            ((sceDmaTag *) *ptr)->next = (sceDmaTag *) vertex;
            ((sceDmaTag *) *ptr)->qwc = nxyzs * 3 / 4U;
            *ptr += 4;

            if (store_net_points) {
                StoreNetPoints(vertex, k);
            }

            if (obj->blockInfo[num].paltype == -1) {
                ((sceDmaTag *) *ptr)->id = 0x10;
                ((sceDmaTag *) *ptr)->next = NULL;
                ((sceDmaTag *) *ptr)->qwc = 1;
                *ptr += 4;

                nrgbs = (k + 7) & 0xFFF8;
                *(*ptr)++ = SCE_VIF1_SET_NOP(0);
                *(*ptr)++ = SCE_VIF1_SET_NOP(0);
                *(*ptr)++ = 0x01000404;
                *(*ptr)++ = 0x6F008056 | (nrgbs << 16); // UNPACK V4-5

                ((sceDmaTag *) *ptr)->id = 0x30;
                ((sceDmaTag *) *ptr)->next = (sceDmaTag *) texUVorRGB;
                ((sceDmaTag *) *ptr)->qwc = nrgbs / 8U;
                *ptr += 4;
            } else {
                ((sceDmaTag *) *ptr)->id = 0x10;
                ((sceDmaTag *) *ptr)->next = NULL;
                ((sceDmaTag *) *ptr)->qwc = 1;
                *ptr += 4;

                nuvs = (k * 3 + 1) & 0xFFFE;
                *(*ptr)++ = SCE_VIF1_SET_NOP(0);
                *(*ptr)++ = SCE_VIF1_SET_NOP(0);
                *(*ptr)++ = 0x01000404;
                *(*ptr)++ = 0x64008056 | (nuvs << 16); // UNPACK V2-32

                ((sceDmaTag *) *ptr)->id = 0x30;
                ((sceDmaTag *) *ptr)->next = (sceDmaTag *) texUVorRGB;
                ((sceDmaTag *) *ptr)->qwc = nuvs / 2U;
                *ptr += 4;

                if (animate_us) {
                    for (u = 0; u < k * 3; u++) {
                        if (NumUAnims >= 256) {
                            printf("Run out of U animations!\n");
                            exit(0);
                        }

                        UAnimInfo[NumUAnims].Ptr = (float *) (((u_int) &texUVorRGB[u * 2 + 1] & 0x0FFFFFFF) | 0x20000000);
                        UAnimInfo[NumUAnims].OriginalUValue = texUVorRGB[u * 2 + 1];
                        NumUAnims++;
                    }
                }
            }

            ((sceDmaTag *) *ptr)->id = 0x10;
            ((sceDmaTag *) *ptr)->next = NULL;
            ((sceDmaTag *) *ptr)->qwc = 1;
            *ptr += 4;

            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = SCE_VIF1_SET_NOP(0);
            *(*ptr)++ = 0x17000000; // MSCNT

            vertex = (float *) (((u_int) (vertex + 28 * 3 * 3) + 15) & ~15);
            if (obj->blockInfo[num].paltype == -1) {
                // A full group of 28 triangles takes four quadwords of eight colours each.
                texUVorRGB = (float *) (((u_int) texUVorRGB + 32 * sizeof(u_short) + 15) & ~15);
            } else {
                texUVorRGB = (float *) (((u_int) (texUVorRGB + 28 * 3 * 2) + 15) & ~15);
            }
        }
    }
}
