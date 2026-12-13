# 02. POINTER

기본 버전에서 검색 결과를 배열 인덱스가 아닌 구조체 주소로 다루도록 확장한 버전입니다.

- `STOCK *findStock(...)`: 검색한 구조체 주소 반환
- `STOCK *s`: 검색된 종목 주소 저장
- `s->name`: 포인터가 가리키는 구조체 멤버 접근
- `NULL`: 검색 실패 표시
- `s - arrList`: 포인터 차이로 배열 인덱스 계산

실행: `gcc main.c -o fintrack`
