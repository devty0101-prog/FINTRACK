#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 10

typedef struct stock {
    int id;
    char name[50];
    char code[10];
    int quantity;
    double buyPrice;
    double currentPrice;
    char priceDate[20];
} STOCK;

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
int findStock(STOCK arrList[], char key[]);
int selectStock(STOCK arrList[]);
void removeStock(STOCK arrList[], int index);
double getRate(STOCK s);
void printHeader(void);
void printStock(STOCK s);
int readInt(char msg[]);
double readPrice(char msg[]);

int count = 0;
int nextId = 1;
double realizedProfit = 0;

int main(void) {
    int menu;
    STOCK stockList[SIZE];

    do {
        printf("\n========== FINTRACK : BASIC ==========\n");
        printf("1. 종목 등록\n2. 전체 종목 조회\n3. 종목 정보 수정\n");
        printf("4. 종목 삭제\n5. 종목 검색\n6. 주식 매수\n7. 주식 매도\n");
        printf("8. 투자 자산 현황\n9. 종목별 수익률\n10. 최고 수익률 종목\n");
        printf("11. 수익률 정렬\n0. 종료\n");
        menu = readInt("메뉴번호 입력 : ");
        switch (menu) {
        case 1: addStock(stockList); break;
        case 2: outputStock(stockList); break;
        case 3: updateStock(stockList); break;
        case 4: deleteStock(stockList); break;
        case 5: searchStock(stockList); break;
        case 6: buyStock(stockList); break;
        case 7: sellStock(stockList); break;
        case 8: calculateAsset(stockList); break;
        case 9: calculateProfit(stockList); break;
        case 10: searchMaxProfit(stockList); break;
        case 11: sortProfit(stockList); break;
        case 0: printf("프로그램을 종료합니다.\n"); break;
        default: printf("잘못된 메뉴입니다.\n");
        }
    } while (menu != 0);
    return 0;
}

// 기본 버전은 메뉴 입력을 정수로 받고, 잘못된 입력은 다시 받는다.
int readInt(char msg[]) {
    int value, result, ch;
    while (1) {
        printf("%s", msg);
        result = scanf("%d", &value);
        if (result == 1) return value;
        if (result == EOF) exit(0);
        while ((ch = getchar()) != '\n' && ch != EOF) { }
        printf("정수를 입력하세요.\n");
    }
}

double readPrice(char msg[]) {
    double value;
    while (1) {
        printf("%s", msg);
        if (scanf("%lf", &value) == 1 && value > 0) return value;
        printf("0보다 큰 숫자를 입력하세요.\n");
        while (getchar() != '\n') { }
    }
}

// 종목코드 또는 종목명을 검색하고, 찾은 배열의 위치(index)를 반환한다.
// 포인터로 주소를 반환하는 대신 정수 위치를 반환하는 것이 기본 버전의 핵심이다.
int findStock(STOCK arrList[], char key[]) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(arrList[i].code, key) == 0 || strcmp(arrList[i].name, key) == 0)
            return i;
    }
    return -1; // -1은 검색 실패를 의미한다.
}

int selectStock(STOCK arrList[]) {
    char key[50];
    int index;
    if (count == 0) { printf("등록된 종목이 없습니다.\n"); return -1; }
    printf("종목 코드 또는 종목명 : ");
    scanf("%49s", key);
    index = findStock(arrList, key);
    if (index == -1) printf("해당 종목이 없습니다.\n");
    return index;
}

void removeStock(STOCK arrList[], int index) {
    int i;
    for (i = index; i < count - 1; i++) arrList[i] = arrList[i + 1];
    count--;
}

double getRate(STOCK s) {
    if (s.buyPrice <= 0) return 0;
    return (s.currentPrice - s.buyPrice) / s.buyPrice * 100.0;
}

void printHeader(void) {
    printf("번호 종목명       코드     수량     매입가     현재가       평가손익   수익률  기준일\n");
    printf("---------------------------------------------------------------------------------------\n");
}

// 구조체 한 개를 값으로 전달받아 출력한다. 이 버전은 포인터 매개변수를 사용하지 않는다.
void printStock(STOCK s) {
    printf("%-4d %-12s %-6s %6d %10.0f %10.0f %14.0f %7.2f%%  %s\n",
        s.id, s.name, s.code, s.quantity, s.buyPrice, s.currentPrice,
        (s.currentPrice - s.buyPrice) * s.quantity, getRate(s), s.priceDate);
}

void addStock(STOCK arrList[]) {
    char code[10]; int i;
    if (count >= SIZE) { printf("최대 %d개까지 등록할 수 있습니다.\n", SIZE); return; }
    printf("종목 코드(6자리) : "); scanf("%9s", code);
    if (strlen(code) != 6) { printf("종목 코드는 6자리로 입력하세요.\n"); return; }
    if (findStock(arrList, code) != -1) { printf("이미 등록된 종목입니다.\n"); return; }
    i = count; // 아직 사용하지 않은 배열의 다음 칸에 등록한다.
    arrList[i].id = nextId++;
    strcpy(arrList[i].code, code);
    printf("종목명(띄어쓰기 없이) : "); scanf("%49s", arrList[i].name);
    arrList[i].buyPrice = readPrice("매입가 : ");
    arrList[i].quantity = readInt("보유 수량 : ");
    arrList[i].currentPrice = readPrice("현재가 : ");
    printf("시세 기준일(예: 20261213) : "); scanf("%19s", arrList[i].priceDate);
    if (arrList[i].quantity <= 0) { printf("수량은 1 이상이어야 합니다.\n"); return; }
    count++;
    printf("종목 등록 완료!\n");
}

void outputStock(STOCK arrList[]) {
    int i;
    if (count == 0) { printf("등록된 종목이 없습니다.\n"); return; }
    printHeader();
    for (i = 0; i < count; i++) printStock(arrList[i]);
}

void updateStock(STOCK arrList[]) {
    int i = selectStock(arrList);
    if (i == -1) return;
    printf("종목명 : "); scanf("%49s", arrList[i].name);
    arrList[i].buyPrice = readPrice("평균 매입가 : ");
    arrList[i].currentPrice = readPrice("현재가 : ");
    arrList[i].quantity = readInt("보유 수량 : ");
    printf("시세 기준일 : "); scanf("%19s", arrList[i].priceDate);
    printf("종목 정보 수정 완료!\n");
}

void deleteStock(STOCK arrList[]) {
    int i = selectStock(arrList);
    if (i == -1) return;
    removeStock(arrList, i);
    printf("종목 삭제 완료!\n");
}

void searchStock(STOCK arrList[]) {
    int i = selectStock(arrList);
    if (i == -1) return;
    printHeader(); printStock(arrList[i]);
}

void buyStock(STOCK arrList[]) {
    int i = selectStock(arrList), qty; double price;
    if (i == -1) return;
    price = readPrice("매수 가격 : "); qty = readInt("매수 수량 : ");
    if (qty <= 0) { printf("수량은 1 이상이어야 합니다.\n"); return; }
    arrList[i].buyPrice = (arrList[i].buyPrice * arrList[i].quantity + price * qty) / (arrList[i].quantity + qty);
    arrList[i].quantity += qty;
    printf("매수 완료. 보유 수량: %d주, 평균 매입가: %.0f원\n", arrList[i].quantity, arrList[i].buyPrice);
}

void sellStock(STOCK arrList[]) {
    int i = selectStock(arrList), qty; double price, profit;
    if (i == -1) return;
    price = readPrice("매도 가격 : "); qty = readInt("매도 수량 : ");
    if (qty <= 0 || qty > arrList[i].quantity) { printf("매도 수량을 확인하세요.\n"); return; }
    profit = (price - arrList[i].buyPrice) * qty;
    realizedProfit += profit; arrList[i].quantity -= qty;
    printf("매도 완료. 실현 손익: %.0f원\n", profit);
    if (arrList[i].quantity == 0) removeStock(arrList, i);
}

void calculateAsset(STOCK arrList[]) {
    int i; double invest = 0, value = 0;
    for (i = 0; i < count; i++) { invest += arrList[i].buyPrice * arrList[i].quantity; value += arrList[i].currentPrice * arrList[i].quantity; }
    printf("총 투자 금액: %.0f원\n총 평가 금액: %.0f원\n총 평가 손익: %.0f원\n누적 실현 손익: %.0f원\n", invest, value, value-invest, realizedProfit);
    if (invest > 0) printf("보유 자산 수익률: %.2f%%\n", (value-invest)/invest*100.0);
}

void calculateProfit(STOCK arrList[]) {
    int i = selectStock(arrList); if (i == -1) return;
    printf("종목명: %s\n평가 손익: %.0f원\n수익률: %.2f%%\n", arrList[i].name,
        (arrList[i].currentPrice-arrList[i].buyPrice)*arrList[i].quantity, getRate(arrList[i]));
}

void searchMaxProfit(STOCK arrList[]) {
    int i, maxIndex = 0;
    if (count == 0) { printf("등록된 종목이 없습니다.\n"); return; }
    for (i = 1; i < count; i++) if (getRate(arrList[i]) > getRate(arrList[maxIndex])) maxIndex = i;
    printHeader(); printStock(arrList[maxIndex]);
}

void sortProfit(STOCK arrList[]) {
    int i, j; STOCK temp;
    for (i = 0; i < count - 1; i++) for (j = 0; j < count - 1 - i; j++)
        if (getRate(arrList[j]) < getRate(arrList[j+1])) { temp=arrList[j]; arrList[j]=arrList[j+1]; arrList[j+1]=temp; }
    printf("수익률 내림차순 정렬 완료.\n"); outputStock(arrList);
}
