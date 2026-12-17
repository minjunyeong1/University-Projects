# Python으로 구현한 구문 분석기

[소스 코드](main.py)에서 lexical 함수가 입력을 토큰으로 나누고, parse 함수가 문장 구조를 검사합니다. 

Python 3 환경에서 이 폴더에 input.txt를 만들고 대입식 한 줄을 입력합니다. 예시 입력은 `a := 2 + 3`입니다.

```sh
python main.py input.txt
```

출력에서 변수에 대입된 값과 인식하지 못한 토큰에 대한 메시지를 확인할 수 있습니다.
