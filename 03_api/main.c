#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif
/* FINTRACK 03_API
   포인터 버전에 공공데이터포털 주식 시세 API 연동 기능을 추가한다.
   API의 종가(clpr)는 실시간 현재가가 아니라 기준일의 종가다.
*/
/* FINTRACK 02_POINTER
   기본 버전에서 발전: 검색 결과를 배열 인덱스가 아닌 구조체 주소로 전달한다.
   수업에서 배운 구조체 배열과 메뉴 구조는 유지한다.
*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>

#define SIZE 10

/* 본인의 공공데이터포털 일반 인증키를 입력한다. 키를 GitHub에 공개하지 말 것. */
#define SERVICE_KEY "YOUR_SERVICE_KEY"
#define API_URL "https://apis.data.go.kr/1160100/service/GetStockSecuritiesInfoService/getStockPriceInfo"

#ifdef _WIN32
#define popen _popen
#define pclose _pclose
#else
#define _popen popen
#define _pclose pclose
#endif

// STOCK형 구조체 선언
typedef struct stock {
    int id;                 // 종목 번호
    char name[50];          // 종목명
    char code[10];          // 종목코드
    int quantity;           // 보유 수량
    double buyPrice;        // 평균 매입 단가
    double currentPrice;    // 현재 입력한 종가
    char priceDate[20];     // 시세 기준일
} STOCK;

// 함수 원형 선언
void addStock(STOCK arrList[]);
void outputStock(STOCK arrList[]);
void updateStock(STOCK arrList[]);
void deleteStock(STOCK arrList[]);
void searchStock(STOCK arrList[]);
void buyStock(STOCK arrList[]);
void sellStock(STOCK arrList[]);
void calculateAsset(STOCK arrList[]);
void calculateProfit(STOCK arrList[]);
void searchMaxProfit(STOCK arrList[]);
void sortProfit(STOCK arrList[]);
int fetchPrice(const char *code, double *price, char *date);
void updatePriceFromAPI(STOCK arrList[]);

// 보조 함수 원형 선언
double readNumber(const char *msg);
int readPositiveInt(const char *msg);
double readPrice(const char *msg);
void readCode(char *code);
STOCK *findStock(STOCK arrList[], const char *key);
STOCK *selectStock(STOCK arrList[]);
void removeStock(STOCK arrList[], int index);
double getRate(const STOCK *s);
void printHeader(void);
void printStock(const STOCK *s);

// 전역변수
int count = 0;                  // 등록된 종목 수
int nextId = 1;                 // 다음 종목 번호
double realizedProfit = 0;      // 누적 실현 손익

// 메인 함수
int main(void) {
	
    int menu;
    
    STOCK stockList[SIZE];	// 구조체 배열 선언

    do {
        printf("\n========== FINTRACK ==========\n\n");
        printf(" 1. 투자 종목 등록\n");
        printf(" 2. 전체 보유 종목 조회\n");
        printf(" 3. 투자 종목 정보 수정\n");
        printf(" 4. 투자 종목 삭제\n");
        printf(" 5. 종목 검색\n");
        printf(" 6. 주식 매수\n");
        printf(" 7. 주식 매도\n");
        printf(" 8. 투자 자산 현황\n");
        printf(" 9. 종목별 수익률 조회\n");
        printf("10. 최고 수익률 종목 조회\n");
        printf("11. 수익률 순서대로 정렬\n");
        printf("12. API로 종가 갱신\n");
        printf(" 0. 프로그램 종료\n\n");

        menu = (int)readNumber("메뉴번호 입력 : ");

        switch (menu) {
        case 1: // 종목 등록
            addStock(stockList);
            break;

        case 2: // 전체 종목 조회
            outputStock(stockList);
            break;

        case 3: // 종목 정보 수정
            updateStock(stockList);
            break;

        case 4: // 종목 삭제
            deleteStock(stockList);
            break;

        case 5: // 종목 검색
            searchStock(stockList);
            break;

        case 6: // 주식 매수
            buyStock(stockList);
            break;

        case 7: // 주식 매도
            sellStock(stockList);
            break;

        case 8: // 전체 투자 자산 현황
            calculateAsset(stockList);
            break;

        case 9: // 종목별 수익률 조회
            calculateProfit(stockList);
            break;

        case 10: // 최고 수익률 종목 조회
            searchMaxProfit(stockList);
            break;

        case 11: // 수익률 내림차순 정렬
            sortProfit(stockList);
            break;

        case 12: // 공공데이터 API에서 종가 조회
            updatePriceFromAPI(stockList);
            break;

        case 0: // 프로그램 종료
            printf("프로그램을 종료합니다.\n");
            break;

        default:
            printf("잘못된 메뉴입니다.\n");
            break;
        }

    } while (menu != 0);

    return 0;
}

// ---------- 입력 함수 ----------

/* 숫자를 입력받는 함수
문자를 입력하면 입력 버퍼를 비우고 다시 입력받는다. */
double readNumber(const char *msg) {
    double value;
    int result, ch;

    while (1) {
        printf("%s", msg);
        result = scanf("%lf", &value);

        if (result == 1) return value;
        if (result == EOF) exit(0);

        while ((ch = getchar()) != '\n' && ch != EOF);
        printf("숫자를 입력하세요.\n");
    }
}

// 1 이상의 정수를 입력받는 함수
int readPositiveInt(const char *msg) {
    double v;

    while (1) {
        v = readNumber(msg);

        if (v >= 1 && v <= 1000000 && v == (int)v)
            return (int)v;

        printf("1~1000000 사이의 정수를 입력하세요.\n");
    }
}

// 0보다 큰 가격을 입력받는 함수
double readPrice(const char *msg) {
    double v;

    while (1) {
        v = readNumber(msg);

        if (v > 0) return v;

        printf("0보다 큰 가격을 입력하세요.\n");
    }
}

// 6자리 종목코드를 입력받는 함수
void readCode(char *code) {	//char *code: 문자열을 전달하는 포인터
    char buf[100];
    int i, ok;

    while (1) {
        printf("종목 코드(6자리) : ");

        if (scanf("%99s", buf) != 1) exit(0);

        ok = (strlen(buf) == 6);

        for (i = 0; ok && i < 6; i++) {
            if (!isalnum((unsigned char)buf[i]))
                ok = 0;
        }

        if (ok) break;

        printf("종목 코드는 6자리입니다. 예) 005930\n");
    }

    strcpy(code, buf);
}

// ---------- 공통 함수 ----------

// 종목코드 또는 종목명이 같은 종목의 주소를 반환한다.
// 포인터는 변수나 배열의 메모리 주소를 저장하는 변수이다.
STOCK *findStock(STOCK arrList[], const char *key) {	// 1) STOCK *findStock() - 포인터 반환
    STOCK *p;	// STOCK *p: p는 STOCK 구조체의 주소를 저장하는 포인터 변수

    for (p = arrList; p < arrList + count; p++) {
        if (strcmp(p->code, key) == 0 ||	// p->code: 포인터가 가리키는 구조체의 code 멤버에 접근
            strcmp(p->name, key) == 0) {
            return p;	//return p: 찾은 종목의 주소를 반환
        }
    }
    return NULL;
}

// 종목코드 또는 종목명을 입력받아 해당 종목의 주소를 반환한다.
STOCK *selectStock(STOCK arrList[]) {
    char key[50];
    STOCK *p;

    if (count == 0) {
        printf("등록된 종목이 없습니다.\n");
        return NULL;
    }

    printf("종목 코드 또는 종목명 : ");

    if (scanf("%49s", key) != 1) exit(0);

    p = findStock(arrList, key);

    if (p == NULL)
        printf("해당 종목이 없습니다.\n");

    return p;
}

// 지정한 배열 위치의 종목을 삭제하고 뒤의 데이터를 앞으로 이동시킨다.
void removeStock(STOCK arrList[], int index) {
    int i;

    for (i = index; i < count - 1; i++) {
        arrList[i] = arrList[i + 1];
    }

    count--;
}

// 수익률 계산 함수
// 수익률 = (현재가 - 매입가) / 매입가 * 100
// const STOCK *s: 원본 구조체의 값을 읽기만 하도록 제한하는 포인터
double getRate(const STOCK *s) {
    if (s->buyPrice <= 0) return 0;

    return (s->currentPrice - s->buyPrice)
           / s->buyPrice * 100.0;
}

// 종목 목록의 제목 출력
void printHeader(void) {
    printf("번호 종목명       코드     수량     매입가     현재가"
           "       평가손익   수익률  기준일\n");

    printf("----------------------------------------------------------------"
           "---------------------\n");
}

// 종목 하나의 상세 정보 출력
void printStock(const STOCK *s) {
    printf("%-4d %-12s %-6s %6d %10.0f %10.0f %14.0f %7.2f%%  %s\n",
           s->id,
           s->name,
           s->code,
           s->quantity,
           s->buyPrice,
           s->currentPrice,
           (s->currentPrice - s->buyPrice) * s->quantity,
           getRate(s),
           s->priceDate);
}

// ---------- 메뉴 함수 ----------

// 1. 종목 등록(Create)
void addStock(STOCK arrList[]) {
    STOCK *s;
    char code[10];

    // 배열의 최대 크기를 확인한다.
    if (count >= SIZE) {
        printf("더 이상 등록할 수 없습니다. (최대 %d개)\n", SIZE);
        return;
    }

    readCode(code);

    // 이미 등록된 종목인지 확인한다.
    if (findStock(arrList, code) != NULL) {
        printf("이미 등록된 종목입니다. 매수 메뉴를 이용하세요.\n");
        return;
    }

    // 배열의 빈 공간에 새로운 종목을 등록한다.
    s = &arrList[count];

    s->id = nextId++;
    strcpy(s->code, code);

    printf("종목명(띄어쓰기 없이) : ");
    if (scanf("%49s", s->name) != 1) exit(0);

    s->buyPrice = readPrice("매입가 : ");
    s->quantity = readPositiveInt("보유 수량 : ");
    s->currentPrice = readPrice("현재가 : ");

    printf("시세 기준일(예: 20261213) : ");
    if (scanf("%19s", s->priceDate) != 1) exit(0);

    count++;

    printf("종목 등록 완료!\n");
}

// 2. 전체 종목 조회(Read)
void outputStock(STOCK arrList[]) {
    int i;

    if (count == 0) {
        printf("등록된 종목이 없습니다.\n");
        return;
    }

    printHeader();

    for (i = 0; i < count; i++) {
        printStock(&arrList[i]);
    }
}

// 3. 종목 정보 수정(Update)
void updateStock(STOCK arrList[]) {
    STOCK *s;

    s = selectStock(arrList);

    if (s == NULL) return;

    printf("\n[현재 종목 정보]\n");
    printHeader();
    printStock(s);

    printf("\n[수정할 정보 입력]\n");

    printf("종목명 : ");
    if (scanf("%49s", s->name) != 1) exit(0);

    s->buyPrice = readPrice("평균 매입가 : ");
    s->currentPrice = readPrice("현재가 : ");
    s->quantity = readPositiveInt("보유 수량 : ");

    printf("시세 기준일 : ");
    if (scanf("%19s", s->priceDate) != 1) exit(0);

    printf("종목 정보 수정 완료!\n");
}

// 4. 종목 삭제(Delete)
void deleteStock(STOCK arrList[]) {
    STOCK *s;
    int index;

    s = selectStock(arrList);

    if (s == NULL) return;

    // 포인터 뺄셈을 통해 배열에서 해당 종목의 위치를 구한다.
    index = (int)(s - arrList);

    removeStock(arrList, index);

    printf("종목 삭제 완료!\n");
}

// 5. 종목 검색(Read)
void searchStock(STOCK arrList[]) {
    STOCK *s;

    s = selectStock(arrList);

    if (s == NULL) return;

    printf("\n[검색 결과]\n");

    printHeader();
    printStock(s);
}

// 6. 주식 매수(Update)
// 추가 매수 후 가중평균 방식으로 평균 매입가를 계산한다.
void buyStock(STOCK arrList[]) {
    STOCK *s;
    double price;
    int qty;

    s = selectStock(arrList);

    if (s == NULL) return;

    price = readPrice("매수 가격 : ");
    qty = readPositiveInt("매수 수량 : ");

    // 기존 매입금액과 새 매수금액을 합산하여 평균 매입가를 구한다.
    s->buyPrice =
        (s->buyPrice * s->quantity + price * qty)
        / (s->quantity + qty);

    s->quantity += qty;

    printf("매수 완료!\n");
    printf("보유 수량 : %d주\n", s->quantity);
    printf("평균 매입가 : %.0f원\n", s->buyPrice);
}

// 7. 주식 매도(Update)
// 매도 수량만큼 보유 수량을 감소시키고 실현 손익을 계산한다.
void sellStock(STOCK arrList[]) {
    STOCK *s;
    double price, profit;
    int qty, index;

    s = selectStock(arrList);

    if (s == NULL) return;

    price = readPrice("매도 가격 : ");
    qty = readPositiveInt("매도 수량 : ");

    // 보유 수량보다 많은 수량을 매도할 수 없도록 검사한다.
    if (qty > s->quantity) {
        printf("보유 수량(%d주)보다 많이 팔 수 없습니다.\n",
               s->quantity);
        return;
    }

    // 매도 손익 = (매도 가격 - 평균 매입가) * 매도 수량
    profit = (price - s->buyPrice) * qty;

    realizedProfit += profit;
    s->quantity -= qty;

    printf("매도 완료!\n");
    printf("실현 손익 : %.0f원\n", profit);

    // 보유 수량이 0이면 배열에서 해당 종목을 삭제한다.
    if (s->quantity == 0) {
        index = (int)(s - arrList);
        removeStock(arrList, index);

        printf("전량 매도되어 목록에서 제거했습니다.\n");
    }
}

// 8. 전체 투자 자산 현황
void calculateAsset(STOCK arrList[]) {
    int i;
    double invest = 0;
    double value = 0;
    double rate;

    if (count == 0) {
        printf("등록된 종목이 없습니다.\n");
        printf("누적 실현 손익 : %.0f원\n", realizedProfit);
        return;
    }

    // 전체 투자금액과 평가금액을 계산한다.
    for (i = 0; i < count; i++) {
        invest += arrList[i].buyPrice * arrList[i].quantity;
        value += arrList[i].currentPrice * arrList[i].quantity;
    }

    printf("\n========== 투자 자산 현황 ==========\n");

    printf("총 투자 금액 : %.0f원\n", invest);
    printf("총 평가 금액 : %.0f원\n", value);
    printf("총 평가 손익 : %.0f원\n", value - invest);
    printf("누적 실현 손익 : %.0f원\n", realizedProfit);

    // 투자금액이 0보다 큰 경우에만 수익률을 계산한다.
    if (invest > 0) {
        rate = (value - invest) / invest * 100.0;
        printf("보유 자산 수익률 : %.2f%%\n", rate);
    }

    // 전체 평가금액이 0보다 큰 경우 종목별 비중을 계산한다.
    if (value > 0) {
        printf("\n[종목별 자산 비중]\n");

        for (i = 0; i < count; i++) {
            printf("%-12s %6.2f%%\n",
                   arrList[i].name,
                   arrList[i].currentPrice * arrList[i].quantity
                   / value * 100.0);
        }
    }
}

// 9. 종목별 수익률 조회
void calculateProfit(STOCK arrList[]) {
    STOCK *s;

    s = selectStock(arrList);

    if (s == NULL) return;

    printf("\n[종목별 수익률]\n");
    printf("종목명 : %s\n", s->name);
    printf("매입가 : %.0f원\n", s->buyPrice);
    printf("현재가 : %.0f원\n", s->currentPrice);
    printf("보유 수량 : %d주\n", s->quantity);
    printf("평가 손익 : %.0f원\n",
           (s->currentPrice - s->buyPrice) * s->quantity);
    printf("수익률 : %.2f%%\n", getRate(s));
}

// 10. 최고 수익률 종목 조회
void searchMaxProfit(STOCK arrList[]) {
    int i;
    int maxIndex = 0;

    if (count == 0) {
        printf("등록된 종목이 없습니다.\n");
        return;
    }

    // 첫 번째 종목을 기준으로 최고 수익률을 비교한다.
    for (i = 1; i < count; i++) {
        if (getRate(&arrList[i]) > getRate(&arrList[maxIndex])) {
            maxIndex = i;
        }
    }

    printf("\n[최고 수익률 종목]\n");

    printHeader();
    printStock(&arrList[maxIndex]);
}

// 11. 수익률 내림차순 버블 정렬
void sortProfit(STOCK arrList[]) {
    int i, j;
    STOCK temp;

    if (count == 0) {
        printf("등록된 종목이 없습니다.\n");
        return;
    }

    /* 버블 정렬은 이웃한 두 원소를 비교하여
    순서가 맞지 않으면 서로 위치를 교환하는 정렬 방식이다.
    수익률이 높은 종목이 앞에 오도록 내림차순으로 정렬한다. */
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {

            if (getRate(&arrList[j]) < getRate(&arrList[j + 1])) {

                // 구조체 변수 temp를 이용하여 두 종목의 정보를 교환한다.
                temp = arrList[j];
                arrList[j] = arrList[j + 1];
                arrList[j + 1] = temp;
            }
        }
    }

    printf("수익률이 높은 순으로 정렬했습니다.\n");

    outputStock(arrList);
}


// API 응답에서 특정 JSON 문자열 필드의 값을 간단히 추출한다.
// 이 방식은 응답 구조가 예상과 다르면 실패할 수 있으므로 학습용으로 사용한다.
static int getJsonString(const char *json, const char *field, char *out, size_t outSize) {
    char pattern[40];
    const char *p, *start;
    size_t len;
    snprintf(pattern, sizeof(pattern), "\"%s\":\"", field);
    p = strstr(json, pattern);
    if (p == NULL) return 0;
    start = p + strlen(pattern);
    p = strchr(start, '"');
    if (p == NULL) return 0;
    len = (size_t)(p - start);
    if (len >= outSize) len = outSize - 1;
    memcpy(out, start, len);
    out[len] = '\0';
    return 1;
}

// 종목코드로 공공데이터포털 주식 시세 API를 호출한다.
// Windows에서는 curl이 설치되어 있어야 하며, API 인증키가 필요하다.
int fetchPrice(const char *code, double *price, char *date) {
    char command[1200];
    char response[20000] = "";
    char line[2048];
    char priceText[40], dateText[20];
    FILE *fp;

    if (strcmp(SERVICE_KEY, "YOUR_SERVICE_KEY") == 0) {
        printf("config 영역에 공공데이터포털 인증키를 입력하세요.\n");
        return 0;
    }

    // likeSrtnCd는 단축 종목코드 조건이다. URL 인코딩이 필요한 키는 별도 처리한다.
    snprintf(command, sizeof(command),
        "curl -L -s \"%s?serviceKey=%s&numOfRows=1&pageNo=1&resultType=json&likeSrtnCd=%s\"",
        API_URL, SERVICE_KEY, code);

    fp = _popen(command, "r");
    if (fp == NULL) {
        printf("curl 실행에 실패했습니다.\n");
        return 0;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strlen(response) + strlen(line) < sizeof(response) - 1)
            strcat(response, line);
    }
    _pclose(fp);

    if (!getJsonString(response, "clpr", priceText, sizeof(priceText)) ||
        !getJsonString(response, "basDt", dateText, sizeof(dateText))) {
        printf("API 응답에서 종가 또는 기준일을 찾지 못했습니다.\n");
        printf("인증키, API 승인 상태, 응답 형식, 종목코드를 확인하세요.\n");
        return 0;
    }

    *price = atof(priceText);
    strcpy(date, dateText);
    return (*price > 0);
}

// 등록된 모든 종목의 종가를 API에서 조회해 currentPrice와 priceDate를 갱신한다.
void updatePriceFromAPI(STOCK arrList[]) {
    int i, success = 0;
    double price;
    char date[20];

    if (count == 0) {
        printf("등록된 종목이 없습니다.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        printf("%s(%s) 시세 조회 중...\n", arrList[i].name, arrList[i].code);
        if (fetchPrice(arrList[i].code, &price, date)) {
            arrList[i].currentPrice = price;
            strcpy(arrList[i].priceDate, date);
            printf("갱신 완료: 종가 %.0f원 / 기준일 %s\n", price, date);
            success++;
        } else {
            printf("갱신 실패: %s\n", arrList[i].code);
        }
    }
    printf("API 갱신 결과: %d / %d개 성공\n", success, count);
}
