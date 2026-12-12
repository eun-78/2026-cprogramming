#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define MAX_SENTENCES 100
#define MAX_LENGTH 500

int main(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    char sentences[MAX_SENTENCES][MAX_LENGTH];
    char input[MAX_LENGTH * 3];

    int sentenceCount = 0;
    int choice;

    // 문장 파일 열기
    FILE *file = fopen("sentences.txt", "r");

    if (file == NULL) {
        printf("문장 파일을 찾을 수 없습니다.\n");
        return 1;
    }

    // sentences.txt에서 문장 읽기
    while (sentenceCount < MAX_SENTENCES &&
           fgets(sentences[sentenceCount], MAX_LENGTH, file) != NULL) {

        // 줄바꿈 제거
        sentences[sentenceCount][strcspn(sentences[sentenceCount], "\n")] = '\0';

        // 빈 줄 제외
        if (strlen(sentences[sentenceCount]) > 0) {
            sentenceCount++;
        }
    }

    fclose(file);

    if (sentenceCount == 0) {
        printf("저장된 문장이 없습니다.\n");
        return 1;
    }

    srand((unsigned int)time(NULL));

    // 메뉴
    printf("=================================\n");
    printf("        타자 연습 프로그램\n");
    printf("=================================\n");
    printf("1. 단문 타자 연습\n");
    printf("2. 장문 타자 연습\n");
    printf("3. 종료\n");
    printf("=================================\n");
    printf("선택: ");

    scanf("%d", &choice);
    getchar();

    // 종료
    if (choice == 3) {
        printf("\n프로그램을 종료합니다.\n");
        return 0;
    }

    // 잘못된 선택
    if (choice != 1 && choice != 2) {
        printf("\n잘못된 선택입니다.\n");
        return 0;
    }

    // =========================
    // 단문 타자 연습
    // =========================
    if (choice == 1) {
        int selected = rand() % sentenceCount;
        int correct = 0;
        int total;
        int inputLength;

        printf("\n=================================\n");
        printf("          단문 타자 연습\n");
        printf("=================================\n");

        printf("\n다음 문장을 입력하세요.\n\n");
        printf("%s\n\n", sentences[selected]);

        printf("입력: ");

        // 시작 시간
        unsigned long long startTime = GetTickCount64();

        fgets(input, sizeof(input), stdin);

        // 종료 시간
        unsigned long long endTime = GetTickCount64();

        input[strcspn(input, "\n")] = '\0';

        total = strlen(sentences[selected]);
        inputLength = strlen(input);

        // 정확한 글자 수 계산
        for (int i = 0; i < total && input[i] != '\0'; i++) {
            if (input[i] == sentences[selected][i]) {
                correct++;
            }
        }

        double elapsedTime = (endTime - startTime) / 1000.0;
        double typingSpeed = 0;

        if (elapsedTime > 0) {
            typingSpeed = (inputLength / elapsedTime) * 60;
        }

        printf("\n=================================\n");
        printf("            입력 결과\n");
        printf("=================================\n");
        printf("입력 시간 : %.2f초\n", elapsedTime);
        printf("전체 글자 수 : %d\n", total);
        printf("입력한 글자 수 : %d\n", inputLength);
        printf("정확한 글자 수 : %d\n", correct);
        printf("타수 : %.0f타/분\n", typingSpeed);

        if (total > 0) {
            printf("정확도 : %.2f%%\n",
                   (double)correct / total * 100);
        }

        printf("=================================\n");
    }

    // =========================
    // 장문 타자 연습
    // =========================
    else if (choice == 2) {
        char longText[MAX_LENGTH * 3] = "";

        // 파일에 있는 문장 3개를 이어 붙임
        int start = rand() % sentenceCount;

        for (int i = 0; i < 3; i++) {
            int index = (start + i) % sentenceCount;

            strcat(longText, sentences[index]);

            if (i < 2) {
                strcat(longText, " ");
            }
        }

        int correct = 0;
        int total;
        int inputLength;

        printf("\n=================================\n");
        printf("          장문 타자 연습\n");
        printf("=================================\n");

        printf("\n다음 문장을 입력하세요.\n\n");
        printf("%s\n\n", longText);

        printf("입력: ");

        // 시작 시간
        unsigned long long startTime = GetTickCount64();

        fgets(input, sizeof(input), stdin);

        // 종료 시간
        unsigned long long endTime = GetTickCount64();

        input[strcspn(input, "\n")] = '\0';

        total = strlen(longText);
        inputLength = strlen(input);

        // 정확한 글자 수 계산
        for (int i = 0; i < total && input[i] != '\0'; i++) {
            if (input[i] == longText[i]) {
                correct++;
            }
        }

        double elapsedTime = (endTime - startTime) / 1000.0;
        double typingSpeed = 0;

        if (elapsedTime > 0) {
            typingSpeed = (inputLength / elapsedTime) * 60;
        }

        printf("\n=================================\n");
        printf("            입력 결과\n");
        printf("=================================\n");
        printf("입력 시간 : %.2f초\n", elapsedTime);
        printf("전체 글자 수 : %d\n", total);
        printf("입력한 글자 수 : %d\n", inputLength);
        printf("정확한 글자 수 : %d\n", correct);
        printf("타수 : %.0f타/분\n", typingSpeed);

        if (total > 0) {
            printf("정확도 : %.2f%%\n",
                   (double)correct / total * 100);
        }

        printf("=================================\n");
    }

    return 0;
}