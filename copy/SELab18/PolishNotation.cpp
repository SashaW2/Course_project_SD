#include "stdafx.h"

vector<LT::Entry> operations;   // Стек для операций
vector<LT::Entry> RPN;         // Массив для выражения в форме обратной польской нотации
LT::Entry fun;

// Определить приоритет операции
int operationPriority(unsigned char operation) {
    switch (operation) {
    case '+': return 1;
    case '-': return 1;
    case '*': return 2;
    case '/': return 2;
    case '%': return 2;
    case '&': return 3;
    case '|': return 3;
    case '~': return 4; // Унарная операция
    default: return -1;
    }
}

// Определить, является ли лексема операцией
bool isOperation(unsigned char value) {
    return value == '+' || value == '-' || value == '*' || value == '/' || value == '%' || value == '&' || value == '|' || value == '~';
}

// Преобразовать выражения в таблице лексем в обратную польскую нотацию
void polishNotation(LT::LexTable& lextable, IT::IdTable& idtable) {
    bool inExpr = false;                // Переменная для отслеживания, находимся мы внутри выражения или нет
    int pos = -1;
    fun.lexema = '#';
    fun.comm = '#';
    fun.idxTI = -1;
    fun.sn = -1;

    for (int i = 0; i < lextable.size; i++) {
        if (lextable.table[i].lexema == '=') {   // Если нашли равно, мы внутри выражения
            inExpr = true;
            pos = i + 1;
            RPN.clear();
            operations.clear();
            continue;
        }

        if (lextable.table[i].lexema == ';' && inExpr) {   // Если нашли конец выражения, завершить обработку
            while (!operations.empty()) {
                RPN.push_back(operations.back());
                operations.pop_back();
            }

            // Обновление таблицы лексем с обратной польской записью и добавление заполнителей
            int rpnSize = RPN.size();
            int ind = 0;
            for (int j = pos; j < pos + rpnSize; j++) {
                lextable.table[j] = RPN[ind];
                ind++;
                // Если таблица идентификаторов указывала на эту лексему
                if (lextable.table[j].idxTI != -1 && idtable.table[lextable.table[j].idxTI].idxfirstLE == -1) {  
                    idtable.table[lextable.table[j].idxTI].idxfirstLE = j;       // Меняем позицию в таблице лексем (мы изменили позицию)
                }
            }
            for (int j = pos + rpnSize; j < i; j++) {
                lextable.table[j].lexema = '№';  // Заполнитель
                lextable.table[j].comm = "№";
                lextable.table[j].idxTI = -1;
                lextable.table[j].sn = -1;
            }
            pos = -1;
            inExpr = false;
        }

        if (inExpr) {
            if (lextable.table[i].lexema == 'i') { // Проверка идентификатора функции
                if (i + 1 < lextable.size && lextable.table[i + 1].lexema == '(') { // Проверка на вызов функции
                    RPN.push_back(fun);
                    RPN.push_back(lextable.table[i]); // Добавляем идентификатор функции в результат
                    i++; // Перейти к следующей лексеме

                    while (lextable.table[i].lexema != ')' && i < lextable.size) {
                        if (lextable.table[i].lexema == 'i' || lextable.table[i].lexema == 'l') {
                            RPN.push_back(lextable.table[i]);
                        }
                        i++;
                    }
                    RPN.push_back(fun);
                }
                else {
                    RPN.push_back(lextable.table[i]); // Добавляем идентификатор в результат
                }
            }
            else if (lextable.table[i].lexema == 'l') { // Если литерал
                if (lextable.table[i].idxTI != -1 && idtable.table[lextable.table[i].idxTI].idxfirstLE == i) {   // Если таблица идентификаторов указывает на данную дексему
                    idtable.table[lextable.table[i].idxTI].idxfirstLE = -1;     // Помещаем туда отличительный символ
                }
                RPN.push_back(lextable.table[i]);
            }
            else if (lextable.table[i].lexema == '-' && (i == pos || lextable.table[i - 1].lexema == '(')) {
                // Обработка унарного минуса
                lextable.table[i].comm = "un";
                operations.push_back(lextable.table[i]);
            }
            else if (isOperation(lextable.table[i].lexema)) {    // Если операция
                while (!operations.empty() && operations.back().lexema != '(' &&
                    operationPriority(operations.back().lexema) >= operationPriority(lextable.table[i].lexema)) {
                    RPN.push_back(operations.back());
                    operations.pop_back();
                }
                operations.push_back(lextable.table[i]);  // Добавляем операцию в стек
            }
            else if (lextable.table[i].lexema == '(') {    // Если открывающая скобка
                operations.push_back(lextable.table[i]);
            }
            else if (lextable.table[i].lexema == ')') {    // Если закрывающая скобка
                while (!operations.empty() && operations.back().lexema != '(') {
                    RPN.push_back(operations.back());
                    operations.pop_back();
                }
                if (!operations.empty()) operations.pop_back();  // Удалить '(' из стека
            }
        }
    }

    std::cout << "\n\nИзменённая таблица лексем с ОПЗ:\n";
    std::cout << std::setfill(' ');

    for (int i = 0; i < lextable.size; i++) // Цикл по всем элементам лексической таблицы
    {
        (std::cout) << i << '\t' << "SN: " << lextable.table[i].sn << ", " // Вывод индекса и серийного номера
            << "IdxTI: " << lextable.table[i].idxTI << ", " // Вывод индекса таблицы идентификаторов
            << "Lexema: " << lextable.table[i].lexema << std::endl; // Вывод лексемы и переход на новую строку
    }

    std::cout << "\n"; // Вывод пустой строки для разделения

    std::cout << "\n\nИзменённая таблица идентификаторов с ОПЗ:\n"; // Вывод заголовка таблицы идентификаторов

    std::cout << std::setfill(' '); // Установка заполнителя пробелами для форматирования

    for (int i = 0; i < idtable.size; i++) { // Цикл по всем элементам таблицы идентификаторов
        std::string type; // Объявление строки для хранения типа данных
        switch (idtable.table[i].iddatatype) { // Определение типа данных идентификатора
        case IT::NUMBER:
            type = "NUMBER"; // Если тип NUMBER
            break;
        case IT::LINE:
            type = "LINE"; // Если тип LINE
            break;
        case IT::UBYTE:
            type = "UBYTE"; // Если тип UBYTE
            break;
        case IT::LOGIC:
            type = "LOGIC"; // Если тип LOGIC
            break;
        default:
            type = "Unknown"; // Если тип неизвестен
        }

        std::string idtype; // Объявление строки для хранения типа идентификатора
        switch (idtable.table[i].idtype) { // Определение типа идентификатора
        case IT::V:
            idtype = "Variable"; // Если тип переменная
            break;
        case IT::F:
            idtype = "Function"; // Если тип функция
            break;
        case IT::P:
            idtype = "Parameter"; // Если тип параметр
            break;
        case IT::L:
            idtype = "Local Variable"; // Если тип локальная переменная
            break;
        default:
            idtype = "Unknown"; // Если тип неизвестен
        }

        // Вывод заголовков столбцов для текущей строки
        std::cout << std::left << std::setw(20) << "Index"
            << std::setw(20) << "IdxfirstLE"
            << std::setw(15) << "ID"
            << std::setw(15) << "Opt"
            << std::setw(10) << "Type";

        // Если идентификатор не является функцией, вывод дополнительных полей
        if (idtable.table[i].idtype != IT::F) {
            if (idtable.table[i].iddatatype == IT::NUMBER) {
                std::cout << std::setw(15) << "NumberValue"; // Вывод заголовка для Number
            }
            else if (idtable.table[i].iddatatype == IT::LINE) {
                std::cout << std::setw(15) << "LineValue"; // Вывод заголовка для типа Line
            }
            else if (idtable.table[i].iddatatype == IT::UBYTE) {
                std::cout << std::setw(15) << "UbyteValue"; // Вывод заголовка для типа Ubyte
            }
            else if (idtable.table[i].iddatatype == IT::LOGIC) {
                std::cout << std::setw(15) << "LogicValue"; // Вывод заголовка для типа Logic
            }
        }
        else {
            std::cout << std::setw(15) << "-"; // Если функция, вывод дефиса вместо значения
        }

        std::cout << std::setw(30) << "Option Name" << "\n"; // Вывод заголовка для имени функции

        // Вывод данных текущей строки таблицы идентификаторов с выравниванием и заданной шириной
        std::cout << std::left << std::setw(20) << i // Вывод индекса
            << std::setw(20) << idtable.table[i].idxfirstLE // Вывод индекса первого элемента лексической таблицы
            << std::setw(15) << idtable.table[i].id // Вывод идентификатора
            << std::setw(15) << idtable.table[i].fun // Вывод функции
            << std::setw(10) << type; // Вывод типа данных

        if (idtable.table[i].idtype != IT::F) { // Если идентификатор не является функцией
            if (idtable.table[i].iddatatype == IT::NUMBER || idtable.table[i].iddatatype == IT::UBYTE) {
                std::cout << std::setw(15) << idtable.table[i].value.vint; // Вывод целочисленного значения
            }
            else if (idtable.table[i].iddatatype == IT::LINE) {
                if (idtable.table[i].value.vstr.empty()) {
                    std::cout << std::setw(15) << "\"\""; // Вывод строкового значения
                }
                else {
                    std::cout << std::setw(15) << idtable.table[i].value.vstr; // Вывод строкового значения
                }
            }
            else if (idtable.table[i].iddatatype == IT::LOGIC) {
                std::cout << std::setw(15) << idtable.table[i].value.vbool; // Вывод логического значения
            }
        }
        else {
            std::cout << std::setw(15) << "-"; // Если функция, вывод дефиса вместо значения
        }

        std::cout << std::setw(30) << idtable.table[i].functionname << "\n"; // Вывод имени функции
    }

    std::cout << '\n'; // Вывод пустой строки для завершения вывода
}
