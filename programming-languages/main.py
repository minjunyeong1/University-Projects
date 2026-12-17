import re
import sys

TOKENLIST = [(1, r'[a-zA-Z_]\w*'), (2, r'\d+'), (3, r':='), (4, r'\+|\-'), (5, r'\*|\/'), (6, r';'), (7, r'\('), (8, r'\)'), (9, r'\n'), (10, r'[ \t]+'), (11, r'.')]

variables = {}
token_string = []
error_code = []
tokenlist = '|'.join(f'({t})' for _, t in TOKENLIST)
next_token = []  
row = []

def lexical(txt):
    global next_token, token_string, row 
    rownum = 1

    for i in re.finditer(tokenlist, txt):
        global error_code
        token = next((num for num, (_, t) in enumerate(TOKENLIST, start=1) if i.group(num)), None) 
        token_lexeme = i.group(token)
        
        if token == 6:  
            next_token.append(token)
            token_string.append(token_lexeme)
            row.append(rownum)
            rownum += 1
        elif token == 10 or token == 9:
            continue
        elif token == 11:
            error_code.append(-1)
            error_code.append(rownum)
            error_code.append(token_lexeme)

            next_token.append(token)
            token_string.append(token_lexeme)
            row.append(rownum)
        else:
            next_token.append(token)
            token_string.append(token_lexeme)
            row.append(rownum)


def get_next_token():
    global current_token, index
    if index < len(next_token):
        current_token = next_token[index]  
        index += 1
    else:
        current_token = None

def program():
    statements()

def statements():
    statement()
    while current_token == 6:
        get_next_token()
        if current_token is None:
            break
        statements()

def peek_next_token(offset=0):
    if index + offset < len(next_token):
        return next_token[index + offset]
    return None

def statement():
    global error_code
    if current_token == 1:
        
        if peek_next_token() != 3: 
            i = 1  
            
            while peek_next_token(i) not in (3, 6) and index + i < len(next_token):
                i += 1
            if peek_next_token(i) == 3:
                error_code.append(7)
                error_code.append(row[index - 1])
                error_code.append(current_token)
                
                while peek_next_token(i) != 6 and index + i < len(next_token):
                    i += 1
                if index + i >= len(next_token):
                    return
                while i > 0:
                    get_next_token()
                    i -= 1
                get_next_token()
            else:
                error_code.append(6)
                error_code.append(row[index - 1])
                error_code.append(current_token)
                while i > 0:
                    get_next_token()
                    i -= 1
                get_next_token()
                
        elif peek_next_token() == 3:
            get_next_token()
            get_next_token()
            expression()
    else:
        i = 1 
        while peek_next_token(i) not in (3, 6) and index + i < len(next_token):
            i += 1
        if peek_next_token(i) == 3:
            error_code.append(7)
            error_code.append(row[index - 1])
            error_code.append(current_token)
            
            while peek_next_token(i) != 6 and index + i < len(next_token):
                i += 1
            if index + i >= len(next_token):
                return
            while i > 0:
                get_next_token()
                i -= 1
            get_next_token()
            
        else:
            error_code.append(6)
            error_code.append(row[index - 1])
            error_code.append(current_token)
            while i > 0:
                get_next_token()
                i -= 1
            get_next_token()
            




def expression():
    term()
    term_tail()

def term_tail():
    global error_code
    if current_token == 4:
        if index > 1 and token_string[index - 1] == token_string[index - 2]:
            if not any(error_code[i] == 3 and error_code[i + 1] == row[index - 1] for i in range(0, len(error_code), 3)):
                token_string[index - 1] = ""
                next_token[index - 1] = ""  
                error_code.append(1)
                error_code.append(row[index - 1])
                error_code.append(token_string[index - 2])


        elif index < len(next_token) - 2 and (next_token[index] in (4, 5, 7, 8) and next_token[index + 1] in (4, 5, 7, 8)):  
            if not any(error_code[i] == 3 and error_code[i + 1] == row[index - 1] for i in range(0, len(error_code), 3)):
                error_code.append(3)
                error_code.append(row[index - 1])
                error_code.append(token_string[index - 1])

        elif index > 1 and next_token[index] == 5:  
            if not any(error_code[i] == 3 and error_code[i + 1] == row[index - 1] for i in range(0, len(error_code), 3)):
                error_code.append(2)
                error_code.append(row[index - 1])
                error_code.append(token_string[index - 1])

        elif index > 1 and next_token[index] == 4 and token_string[index - 1] != token_string[index]:  
            if not any(error_code[i] == 3 and error_code[i + 1] == row[index - 1] for i in range(0, len(error_code), 3)):
                error_code.append(2)
                error_code.append(row[index - 1])
                error_code.append(token_string[index - 1])

        get_next_token()
        term()
        term_tail()

    elif current_token == 11:
        get_next_token()
        term()
        term_tail()

def term():
    factor()
    factor_tail()

def factor_tail():
    if current_token == 5:
        if index > 1 and token_string[index - 1] == token_string[index - 2]:
            if not any(error_code[i] == 3 and error_code[i + 1] == row[index - 1] for i in range(0, len(error_code), 3)):
                token_string[index - 1] = ""
                next_token[index - 1] = ""  
                error_code.append(1)
                error_code.append(row[index - 1])
                error_code.append(token_string[index - 2])


        elif index < len(next_token) - 2 and (next_token[index] in (4, 5, 7, 8) and next_token[index + 1] in (4, 5, 7, 8)): 
            if not any(error_code[i] == 3 and error_code[i + 1] == row[index - 1] for i in range(0, len(error_code), 3)):
                error_code.append(3)
                error_code.append(row[index - 1])
                error_code.append(token_string[index - 1])

        elif index > 1 and next_token[index] == 4 and next_token[index + 1] not in (4, 5): 
            if not any(error_code[i] == 3 and error_code[i + 1] == row[index - 1] for i in range(0, len(error_code), 3)):
                error_code.append(2)
                error_code.append(row[index - 1])
                error_code.append(token_string[index - 1])

        elif index > 1 and next_token[index] == 5 and token_string[index - 1] != token_string[index]:  
            if not any(error_code[i] == 3 and error_code[i + 1] == row[index - 1] for i in range(0, len(error_code), 3)):
                error_code.append(2)
                error_code.append(row[index - 1])
                error_code.append(token_string[index - 1])

        get_next_token()
        factor()
        factor_tail()

    elif current_token == 11:
        get_next_token()
        factor()
        factor_tail()

def factor():
    global error_code
    
    if current_token == 7:
        get_next_token()
        expression()
        
        if current_token == 8:
            get_next_token()
        else:
            error_code.append(4)
            error_code.append(row[index - 1])
            error_code.append(current_token)

    elif current_token == 1:
        get_next_token()
        
    elif current_token == 2:
        get_next_token()
    
    elif current_token == 4:
        pass
    
    elif current_token == 5:
        pass

    else:
        if not any(error_code[i] == 6 and error_code[i + 1] == row[index - 1] for i in range(0, len(error_code), 3)):
            error_code.append(5)
            error_code.append(row[index - 1])
            error_code.append(current_token)

def parse(token_list):
    global tokens, index
    tokens = token_list
    index = 0
    
    get_next_token()
    program()

    if token_string[-1] != ';':
        token_string.append(';')
        token_list.append(6)

def evaluate_expression(expression):
    operators = []
    values = []

    def apply_operator():
        right = values.pop()
        left = values.pop()
        operator = operators.pop()
        if right == "Unknown" or left == "Unknown":
            values.append("Unknown")
            return
        if operator == '+':
            values.append(left + right)
        elif operator == '-':
            values.append(left - right)
        elif operator == '*':
            values.append(left * right)
        elif operator == '/':
            values.append(left / right)

    def precedence(op):
        if op in ('+', '-'):
            return 1
        elif op in ('*', '/'):
            return 2
        return 0

    i = 0
    while i < len(expression):
        token = expression[i]

        if token.isdigit():
            values.append(int(token))
        elif token in variables:
            values.append(variables[token] if variables[token] != "Unknown" else "Unknown")
        elif token == '(':
            operators.append(token)
        elif token == ')':
            while operators and operators[-1] != '(':
                apply_operator()
            operators.pop()
        elif token in ('+', '-', '*', '/'):
            while (operators and operators[-1] != '(' and
                   precedence(operators[-1]) >= precedence(token)):
                apply_operator()
            operators.append(token)
        i += 1

    while operators:
        apply_operator()

    return values[0] if values else None

variables = {var: "Unknown" for var in token_string if var.isidentifier()}


def execute_token_string(token_string):
    i = 0
    while i < len(token_string):
        lexeme = token_string[i]

        if lexeme == ':=':
            var_name = token_string[i - 1]
            expression = []
            i += 1

            while i < len(token_string) and token_string[i] != ';':
                if token_string[i] not in variables and not token_string[i].isdigit() and token_string[i] not in ('+', '-', '*', '/',"",'(',')'):
                    variables[token_string[i]] = "Unknown"
                
                expression.append(token_string[i])
                i += 1

            result = evaluate_expression(expression)
            variables[var_name] = result if result is not None else "Unknown"

        i += 1

def check_is_Unknown(token_string):
    i = 0
    r = 1
    var = []
    while i < len(token_string):
        lexeme = token_string[i]

        if lexeme == ':=':
            var_name = token_string[i - 1]

            i += 1

            while i < len(token_string) and token_string[i] != ';':
            
                if not token_string[i].isdigit() and token_string[i] not in ('+', '-', '*', '/', '', '(', ')'):
                    if token_string[i] not in var:
                        error_code.append(8)
                        error_code.append(r)
                        error_code.append(token_string[i]) 
                
                i += 1
        
            var.append(var_name)
            
            r += 1    

        i += 1

if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("python main.py <파일이름>")
        sys.exit(1)
    
    filename = sys.argv[1]
    try:
        with open(filename, 'r') as file:
            txt = file.read()
            lexical(txt)  
            
            parse(next_token)  
            check_is_Unknown(token_string)

            variables = {}
            
            id = 0
            con = 0
            op = 0
            error = 0
            can_cal = 1
            
            for i in range(len(token_string)):
                print(token_string[i], end='')
                
                if next_token[i] == 1:
                    id += 1
                elif next_token[i] == 2:
                    con += 1
                elif next_token[i] in (4, 5):
                    op += 1
                
                if i < len(token_string) - 2 and row[i] != row[i + 1]:
                    error_found = False
                    for j in range(0, len(error_code), 3):
                        if error_code[j + 1] == row[i]:
                            error_found = True
                            if error_code[j] == 1:
                                print(f"\n(Warning) “중복 연산자 ({error_code[j + 2]}) 제거”")
                            elif error_code[j] == 2:
                                print("\n(Error) “다른 OP가 연속으로 나옴” ")
                                can_cal = 0
                            elif error_code[j] == 3:
                                print("\n(Error) “너무 많은 OP가 연속으로 나옴” ")
                                can_cal = 0
                            elif error_code[j] == 4:
                                print(f"\n(Error) “괄호가 닫히지 않음”")
                                can_cal = 0
                            elif error_code[j] == 5:
                                print(f"\n(Error) “:=이후 잘못된 토큰”")
                                can_cal = 0
                            elif error_code[j] == 6:
                                print(f"\n(Error) “':='가 없음”")
                                can_cal = 0
                            elif error_code[j] == 7:
                                print(f"\n(Error) “식별자로 시작하지 않음”")
                                can_cal = 0
                            elif error_code[j] == 8:
                                print(f"\n(Error) “정의되지 않은 변수({error_code[j + 2]})가 참조됨” ")
                            elif error_code[j] == -1:
                                print(f"\n(Error) “정의되지 않은 {error_code[j + 2]}포함”")
                                can_cal = 0
        
                    if not error_found:
                        print("\n<OK>")
                
                    print("ID:", id, "CONST:", con, "OP:", op, "\n")
                
                    id = 0
                    con = 0
                    op = 0
                    
            error_found = False
            for j in range(0, len(error_code), 3):
                if error_code[j + 1] == row[i]:
                    error_found = True
                    if error_code[j] == 1:
                        print(f"\n(Warning) “중복 연산자 ({error_code[j + 2]}) 제거”")
                    elif error_code[j] == 2:
                        print("\n(Error) “다른 OP가 연속으로 나옴” ")
                        can_cal = 0
                    elif error_code[j] == 3:
                        print("\n(Error) “너무 많은 OP가 연속으로 나옴” ")
                        can_cal = 0
                    elif error_code[j] == 4:
                        print(f"\n(Error) “괄호가 닫히지 않음”")
                        can_cal = 0
                    elif error_code[j] == 5:
                        print(f"\n(Error) “:=이후 잘못된 토큰”")
                        can_cal = 0
                    elif error_code[j] == 6:
                        print(f"\n(Error) “':='가 없음”")
                        can_cal = 0
                    elif error_code[j] == 7:
                        print(f"\n(Error) “식별자로 시작하지 않음”")
                        can_cal = 0
                    elif error_code[j] == 8:
                            print(f"\n(Error) “정의되지 않은 변수({error_code[j + 2]})가 참조됨” ")
                    elif error_code[j] == -1:
                        print(f"\n(Error) “정의되지 않은 {error_code[j + 2]}포함”")
                        can_cal = 0
        
            if not error_found:
                print("\n<OK>")
                
            print("ID:", id, "CONST:", con, "OP:", op, "\n")
            
        if can_cal == 1:
            execute_token_string(token_string)
            print("Result ==> " + "; ".join([f"{var}: {value}" for var, value in variables.items()]))
        elif can_cal == 0:
            error_rows = set(error_code[i + 1] for i in range(0, len(error_code), 3) if error_code[i] != 1)

            new_string = []
            
            for i, lexeme in enumerate(token_string):
                if row[i] not in error_rows:
                    new_string.append(lexeme)
            execute_token_string(new_string)          
            error_8_rows = set(
            error_code[i + 1] for i in range(0, len(error_code), 3)
            if error_code[i] == 8 and 6 not in error_code[i:i + 3] and 7 not in error_code[i:i + 3] and -1 not in error_code[i:i + 3])

            output_values = []

            for i, lexeme in enumerate(token_string):
                if row[i] in error_8_rows and lexeme != ':=':  
                    value = variables.get(lexeme, "Unknown") 
                    output_key = f"{lexeme}_{row[i]}"
                    if value == "Unknown":
                        output_values.append(f"{output_key}: Unknown") 
                    else:
                        output_values.append(f"{output_key}: {value}") 
                        error_8_rows.remove(row[i])

            result_values = "; ".join([f"{var}: {value}" for var, value in variables.items()])
            extra_values = "; ".join(output_values)
            print(f"Result ==> {result_values}; {extra_values}")
                 
    except FileNotFoundError:
        print(f"{filename} 찾을 수 없음")