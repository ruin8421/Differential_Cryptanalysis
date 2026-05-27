#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdint.h>

#include <stdio.h>
#include <stdint.h>

// 16비트 오른쪽 로테이션(ROR) 함수: 3비트 회전
uint16_t rotate_right3(uint16_t value) {
    return (value >> 3) | (value << 13);
}

int main() {
    int Sbox[16] = { 1, 3, 10, 7, 15, 12, 4, 6, 9, 13, 2, 8, 0, 14, 5, 11 };

    // 키 후보의 점수를 저장할 배열 (0 ~ 65535)
    int k_score[65536] = { 0 };
    uint32_t p1, p2, c1, c2;
    uint16_t c1l, c2l, v1, v2;
    uint8_t l1[2], l2[2], l3[2], l4[2];

    // --- 1차 필터링: test1.txt (입력차분 0x5000, 출력차분 0, 3, 0, 0) ---
    FILE* fp1 = fopen("test1_1.txt", "r");
    if (fp1 != NULL) {
        printf("test1.txt 분석 중...\n");
        while (fscanf(fp1, "%X %X %X %X", &p1, &p2, &c1, &c2) == 4) {
            c1l = (uint16_t)(c1 & 0xFFFF);
            c2l = (uint16_t)(c2 & 0xFFFF);

            if ((c1l ^ c2l) == 0x5000) {
                for (int k = 0; k < 65536; k++) {
                    v1 = rotate_right3(c1l ^ (uint16_t)k);
                    v2 = rotate_right3(c2l ^ (uint16_t)k);

                    if ((Sbox[(v1 >> 12) & 0xF] ^ Sbox[(v2 >> 12) & 0xF]) == 0 &&
                        (Sbox[(v1 >> 8) & 0xF] ^ Sbox[(v2 >> 8) & 0xF]) == 3 &&
                        (Sbox[(v1 >> 4) & 0xF] ^ Sbox[(v2 >> 4) & 0xF]) == 0 &&
                        (Sbox[v1 & 0xF] ^ Sbox[v2 & 0xF]) == 0) {
                        k_score[k]++;
                    }
                }
            }
        }
        fclose(fp1);
    }
    else {
        printf("test1.txt 파일을 열 수 없습니다.\n");
    }

    // --- 2차 필터링: test1_2.txt (입력차분 0x0050, 출력차분 0, 0, 0, 3) ---
    FILE* fp2 = fopen("test1_2.txt", "r");
    if (fp2 != NULL) {
        printf("test1_2.txt 분석 중...\n");
        while (fscanf(fp2, "%X %X %X %X", &p1, &p2, &c1, &c2) == 4) {
            c1l = (uint16_t)(c1 & 0xFFFF);
            c2l = (uint16_t)(c2 & 0xFFFF);

            if ((c1l ^ c2l) == 0x0050) {
                for (int k = 0; k < 65536; k++) {
                    v1 = rotate_right3(c1l ^ (uint16_t)k);
                    v2 = rotate_right3(c2l ^ (uint16_t)k);

                    // 조건: 0, 0, 0, 3
                    if ((Sbox[(v1 >> 12) & 0xF] ^ Sbox[(v2 >> 12) & 0xF]) == 0 &&
                        (Sbox[(v1 >> 8) & 0xF] ^ Sbox[(v2 >> 8) & 0xF]) == 0 &&
                        (Sbox[(v1 >> 4) & 0xF] ^ Sbox[(v2 >> 4) & 0xF]) == 0 &&
                        (Sbox[v1 & 0xF] ^ Sbox[v2 & 0xF]) == 3) {
                        k_score[k]++;
                    }
                }
            }
        }
        fclose(fp2);
    }
    else {
        printf("test1_2.txt 파일을 열 수 없습니다.\n");
    }

    // --- 결과 도출: 가장 높은 점수를 받은 K 탐색 ---
    int max_count = 0;
    uint16_t best_k = 0;
    for (int k = 0; k < 65536; k++) {
        if (k_score[k] > max_count) {
            max_count = k_score[k];
            best_k = (uint16_t)k;
        }
    }

    printf("\n--------------------------------------\n");
    printf("복합 차분 분석 결과\n");
    printf("최종 결정된 키 K: 0x%04X\n", best_k);
    printf("최다 누적 카운트: %d\n", max_count);
    printf("--------------------------------------\n");

    return 0;
}