#include "stdafx.h"

namespace GC {
	void generateASMCode(LT::LexTable lextable, IT::IdTable idtable) {
		string assemblyCode = "";    // Строка для кода на языке ассемблер

		assemblyCode += ".586\n";    // Система команд(процессор Pentium)
		assemblyCode += ".model flat, stdcall\n";    // Модель памяти, соглашение о вызовах
		assemblyCode += "includelib kernel32.lib\n";   // Компановщику: компоновать с kernel32
		assemblyCode += "includelib libucrt.lib\n";    // Компановщику: компоновать с libucrt.lib
		assemblyCode += "includelib BASLib.lib\n\n";   // Компановщику: компоновать с BASLib
		assemblyCode += "concatstr proto: dword, :dword\n";  // Прототип сиандартной функции concatstr
		assemblyCode += "copystr proto: dword, :dword\n";   // Прототип сиандартной функции copystr
		assemblyCode += "isnegative proto: sdword\n";   // Прототип сиандартной функции isNegative
		assemblyCode += "getsum proto: sdword, :sdword\n";   // Прототип сиандартной функции getSum
		assemblyCode += "getmax proto: sdword, :sdword\n";   // Прототип сиандартной функции getMax
		assemblyCode += "outstr proto: dword\n";   // Прототип сиандартной функции outstr
		assemblyCode += "outint proto: sdword\n";   // Прототип сиандартной функции outint
		assemblyCode += "ExitProcess proto: dword\n\n";  // Прототип функции для того, чтобы закончить процесс Windows
		assemblyCode += ".stack 4096\n\n";  // Выделение стека
		assemblyCode += ".const\n";
		
		assemblyCode += "    errorOverflow    byte    \"Error: Overflow has been reached\", 0\n";
		assemblyCode += "    errorDivisionByZero    byte    \"Error: division by zero\", 0\n";
		assemblyCode += "    errorUnsignedNumber    byte    \"Error: The unsigned number must be greater than 0\", 0\n";

		for (int i = 0; i < idtable.size; i++) {
			if (idtable.table[i].fun == "" && idtable.table[i].functionname == "") {
				assemblyCode += "    " + idtable.table[i].id + "    ";   // Устанавливаем название

				if (idtable.table[i].iddatatype == IT::LINE) {
					assemblyCode += "byte    \"" + idtable.table[i].value.vstr + "\", 0\n";  // Устанавливаем размер и значение  
				}
				else if (idtable.table[i].iddatatype == IT::LOGIC) {    // Если тип данных Logic
					assemblyCode += "byte    " + to_string(idtable.table[i].value.vbool == "true" ? 1 : 0) + "\n";
				}
				else if (idtable.table[i].iddatatype == IT::NUMBER) {   // Если тип данных Number
					assemblyCode += "sdword    " + to_string(idtable.table[i].value.vint) + "\n"; // Устанавливаем размер и значение
				}
				else if (idtable.table[i].iddatatype == IT::UBYTE) {    // Если тип данных Ubyte
					assemblyCode += "byte    " + to_string(idtable.table[i].value.vint) + "\n"; // Устанавливаем размер и значение 
				}
			}
		}

		assemblyCode += "\n.data\n";   // Секция для переменных

		for (int i = 0; i < idtable.size; i++) {   // Проходим по таблице идентификаторов
			if ((idtable.table[i].fun != "" && idtable.table[i].idtype != IT::P) &&
				idtable.table[i].functionname == "") {    // Если не литерал и не параметр и не функция
				assemblyCode += "    " + idtable.table[i].id;   // Устанавливаем название
				
				assemblyCode += "_" + idtable.table[i].fun + "    ";
				idtable.table[i].id += "_" + idtable.table[i].fun;      // Меняем название идентификатора
				
				if (idtable.table[i].iddatatype == IT::LINE) {
					assemblyCode += "byte    255 dup(0)\n";               // Устанавливаем размер и значение  
				}
				else if (idtable.table[i].iddatatype == IT::LOGIC) {    // Если тип данных Logic
					assemblyCode += "byte    0\n";           // Устанавливаем размер и значение 
				}
				else if (idtable.table[i].iddatatype == IT::NUMBER) {   // Если тип данных Number
					assemblyCode += "sdword    0\n";                     // Устанавливаем размер и значение
				}
				else if (idtable.table[i].iddatatype == IT::UBYTE) {    // Если тип данных Ubyte
					assemblyCode += "byte    0\n";                      // Устанавливаем размер и значение 
				}
			}
		}

		assemblyCode += "\n.code\n";   // Секция кода
		assemblyCode += "overflow:\n";   // Метка переполение
		// Выводим ошибку переполнение в консоль
		assemblyCode += "    push offset errorOverflow\n";
		assemblyCode += "    call outstr\n";
		assemblyCode += "    push 1\n";  
		assemblyCode += "    call ExitProcess\n\n";  // Завершение программы с ошибкой
		assemblyCode += "division_by_zero:\n";   // Метка деление на ноль
		assemblyCode += "    push offset errorDivisionByZero\n";
		assemblyCode += "    call outstr\n";
		assemblyCode += "    push 1\n";
		assemblyCode += "    call ExitProcess\n\n";  // Завершение программы с ошибкой
		assemblyCode += "unsigned_number:\n";
		assemblyCode += "    push offset errorUnsignedNumber\n";
		assemblyCode += "    call outstr\n";
		assemblyCode += "    push 1\n";
		assemblyCode += "    call ExitProcess\n\n";  // Завершение программы с ошибкой

		bool inFunction = false;   // Переменная для отслеживания, находимся мы внутри функции или нет
		string functionName = "";  // Переменная для хранения имени функции
		int conditionCount = 0;    // Счётчик условных переходов
		int copyLoopCount = 0;
		int notCount = 0;
		bool inCondition = false;  // Переменная для отслеживания, находимся мы внутри условной конструкции или нет

		for (int i = 0; i < lextable.size; i++) {   // Проходим по таблице лексем
            switch (lextable.table[i].lexema) {
			case 'f':   // Если текущая лексема - это функция
			{
				if (lextable.table[i + 1].idxTI != -1) {   // Если функция определена
					inFunction = true;

					// Определяем процедуру со всеми параметрами
					assemblyCode += idtable.table[lextable.table[i + 1].idxTI].functionname + " proc, ";
					functionName = idtable.table[lextable.table[i + 1].idxTI].functionname;  // Запоминаем название функции
					i += 3;  // Перепрыгиваем к параметрам 

					bool parmFlag = false;
					while (lextable.table[i].lexema != '{') {
						// Если это параметр и он определён, добавляем его в параметры процедуры
						if (lextable.table[i].lexema == 'i' && lextable.table[i].idxTI != -1) {
							if (parmFlag) {
								assemblyCode += ", ";
							}
							assemblyCode += idtable.table[lextable.table[i].idxTI].id + ": ";
							if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::LINE) {   // Если тип данных Line 
								assemblyCode += "dword";                                        // Устанавливаем размер   
								parmFlag = true;
							}
							else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::LOGIC) {    // Если тип данных Logic
								assemblyCode += "byte";                                                   // Устанавливаем размер 
								parmFlag = true;
							}
							else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::NUMBER) {   // Если тип данных Number
								assemblyCode += "sdword";                                                  // Устанавливаем размер
								parmFlag = true;
							}
							else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::UBYTE) {    // Если тип данных Ubyte
								assemblyCode += "byte";                                                   // Устанавливаем размер 
								parmFlag = true;
							}
						}
						i++;  // Переходим к следующей лексеме
					}
					assemblyCode += "\n";
				}
				break;
			}
			case 'm':   // Если текущая лексема - main
			{
				functionName = "main";
				inFunction = true;

				assemblyCode += "main proc\n";  // Начинаем процедуру main

				break;
			}
			case '=':   // Если мы встретили выражение
			{
				LT::Entry result = lextable.table[i - 1];  // Сохранили переменную, куда присваиваем выражение
				bool biOperation = false;
				i++;  // Переходим в выражение
				if (result.idxTI != -1) {
					while (lextable.table[i].lexema != ';') {
						if (lextable.table[i].lexema == 'i' || lextable.table[i].lexema == 'l') {
							if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::LINE) {
								assemblyCode += "    push offset " + idtable.table[lextable.table[i].idxTI].id + "\n";
							}
							else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::UBYTE ||
								idtable.table[lextable.table[i].idxTI].iddatatype == IT::LOGIC) {
								assemblyCode += "    mov al, " + idtable.table[lextable.table[i].idxTI].id + "\n";
								assemblyCode += "    movzx eax, al\n";
								assemblyCode += "    push eax\n";
							}
							else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::NUMBER) {
								assemblyCode += "    push " + idtable.table[lextable.table[i].idxTI].id + "\n";
							}
						}
						else if (lextable.table[i].lexema == '#') {
							i++;  // Переходим на вызов функции
							if (lextable.table[i].idxTI != -1 || (lextable.table[i].comm == LIB_FUNCTION1 ||
								lextable.table[i].comm == LIB_FUNCTION2 || 
								lextable.table[i].comm == LIB_FUNCTION3 || 
								lextable.table[i].comm == LIB_FUNCTION4 || 
								lextable.table[i].comm == LIB_FUNCTION5)) {
								string funName;
								if (lextable.table[i].comm == LIB_FUNCTION1)
								{
									funName = LIB_FUNCTION1;
								}
								else if (lextable.table[i].comm == LIB_FUNCTION2) {
									funName = LIB_FUNCTION2;
								}
								else if (lextable.table[i].comm == LIB_FUNCTION3) {
									funName = LIB_FUNCTION3;
								}
								else if (lextable.table[i].comm == LIB_FUNCTION4) {
									funName = LIB_FUNCTION4;
								}
								else if (lextable.table[i].comm == LIB_FUNCTION5) {
									funName = LIB_FUNCTION5;
								}
								else {
									funName = idtable.table[lextable.table[i].idxTI].functionname;  // Сохраняем название функции
								}

								while (lextable.table[i].lexema != '#') {
									i++;
								}

								i--;
								while (lextable.table[i - 1].lexema != '#') {  // Пока читаем параметры
									if (lextable.table[i].idxTI != -1) {
										if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::LINE) {
											if (idtable.table[lextable.table[i].idxTI].idtype != IT::P) {
												assemblyCode += "    push offset " + 
													idtable.table[lextable.table[i].idxTI].id + "\n";
											}
											else {
												assemblyCode += "    push " + 
													idtable.table[lextable.table[i].idxTI].id + "\n";
											}
										}
										else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::NUMBER) {
											assemblyCode += "    push " + 
												idtable.table[lextable.table[i].idxTI].id + "\n";
										}
										else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::UBYTE ||
											idtable.table[lextable.table[i].idxTI].iddatatype == IT::LOGIC) {
											assemblyCode += "    mov al, " + 
												idtable.table[lextable.table[i].idxTI].id + "\n";
											assemblyCode += "    movzx eax, al\n";
											assemblyCode += "    push eax\n";
										}
									}

									i--;
								}

								i++;
								while (lextable.table[i].lexema != '#') i++;

								assemblyCode += "    call " + funName + "\n";
								assemblyCode += "    push eax\n";
							}
						}
						else if (isOperation(lextable.table[i].lexema)) {
							if ((lextable.table[i].lexema == '-' && lextable.table[i].comm == "un") ||
								lextable.table[i].lexema == '~') {
								switch (lextable.table[i].lexema) {
								case '-':
								{
									assemblyCode += "    pop eax\n";
									assemblyCode += "    neg eax\n";
									assemblyCode += "    push eax\n";
									break;
								}

								case '~':
								{
									assemblyCode += "    pop eax\n";
									assemblyCode += "    cmp eax, 255\n";
									assemblyCode += "    jg notWithNumber" + to_string(notCount) + "\n";
									assemblyCode += "    cmp eax, 0\n";
									assemblyCode += "    jl notWithNumber" + to_string(notCount) + "\n";
									assemblyCode += "    not al\n";
									assemblyCode += "    push eax\n";
									assemblyCode += "    jmp continueExecution" + to_string(notCount) + "\n";
									assemblyCode += "    notWithNumber" + to_string(notCount) + ":\n";
									assemblyCode += "    not eax\n";
									assemblyCode += "    push eax\n";
									assemblyCode += "    continueExecution" + to_string(notCount) + ":\n";
									notCount++;
									break;
								}
								}
							}
							else {
								switch (lextable.table[i].lexema) {
								case '+':
								{
									assemblyCode += "    pop ebx\n";
									assemblyCode += "    pop eax\n";
									assemblyCode += "    add eax, ebx\n";
									assemblyCode += "    jo overflow\n";
									assemblyCode += "    push eax\n";
									break;
								}
								case '-':
								{
									assemblyCode += "    pop ebx\n";
									assemblyCode += "    pop eax\n";
									assemblyCode += "    sub eax, ebx\n";
									assemblyCode += "    jo overflow\n";
									assemblyCode += "    push eax\n";
									break;
								}
								case '*':
								{
									assemblyCode += "    pop ebx\n";
									assemblyCode += "    pop eax\n";
									assemblyCode += "    imul eax, ebx\n";
									assemblyCode += "    jo overflow\n";
									assemblyCode += "    push eax\n";
									break;
								}
								case '/':
								{
									assemblyCode += "    pop ebx\n";
									assemblyCode += "    pop eax\n";
									assemblyCode += "    cmp ebx, 0\n";
									assemblyCode += "    je division_by_zero\n";
									assemblyCode += "    xor edx, edx\n";
									assemblyCode += "    idiv ebx\n";
									assemblyCode += "    push eax\n";
									break;
								}
								case '%':
								{
									assemblyCode += "    pop ebx\n";
									assemblyCode += "    pop eax\n";
									assemblyCode += "    div ebx\n";
									assemblyCode += "    push edx\n";
									break;
								}
								case '&':
								{
									assemblyCode += "    pop ebx\n";
									assemblyCode += "    pop eax\n";
									assemblyCode += "    and eax, ebx\n";
									assemblyCode += "    push eax\n";
									break;
								}
								case '|':
								{
									assemblyCode += "    pop ebx\n";
									assemblyCode += "    pop eax\n";
									assemblyCode += "    or eax, ebx\n";
									assemblyCode += "    push eax\n";
									break;
								}
								}
							}
						}

						i++;  // Переходим к следующей лексеме
					}

					if (idtable.table[result.idxTI].iddatatype == IT::NUMBER) {
						assemblyCode += "    pop eax\n";
						assemblyCode += "    mov " + idtable.table[result.idxTI].id + ", eax\n";
					}
					else if (idtable.table[result.idxTI].iddatatype == IT::UBYTE) {
						assemblyCode += "    pop eax\n";
						assemblyCode += "    cmp eax, 255\n";
						assemblyCode += "    jg overflow\n";
						assemblyCode += "    cmp eax, 0\n";
						assemblyCode += "    jl unsigned_number\n";
						assemblyCode += "    mov " + idtable.table[result.idxTI].id + ", al\n";
					}
					else if (idtable.table[result.idxTI].iddatatype == IT::LOGIC) {
						assemblyCode += "    pop eax\n";
						assemblyCode += "    mov " + idtable.table[result.idxTI].id + ", al\n";
					}
					else if (idtable.table[result.idxTI].iddatatype == IT::LINE) {
						assemblyCode += "    pop esi\n";
						assemblyCode += "    mov edi, offset " + idtable.table[result.idxTI].id + "\n";
						assemblyCode += "    copy_loop" + to_string(copyLoopCount) + ":\n";
						assemblyCode += "    mov al, [esi]\n";
						assemblyCode += "    mov [edi], al\n";
						assemblyCode += "    inc esi\n";
						assemblyCode += "    inc edi\n";
						assemblyCode += "    cmp al, 0\n";
						assemblyCode += "    jne copy_loop" + to_string(copyLoopCount) + "\n";
						copyLoopCount++;
					}
				}
				break;
			}
			case 'w':   // Если текущая лексема - условная конструкция
			{
				if (lextable.table[i + 2].idxTI != -1) {  // Если условие определено
					// Проверка условия
					assemblyCode += "    cmp " + idtable.table[lextable.table[i + 2].idxTI].id + ", 1\n";
					// В случае не равенства, переходим по метке
					assemblyCode += "    jne continue_" + to_string(conditionCount) + "\n\n";  
					assemblyCode += "condition_" + to_string(conditionCount) + ":\n";  // Метка условия
				}
				inCondition = true;

				break;
			}
			case '}':   
			{
				if (inFunction && inCondition) {
					inCondition = false;
					assemblyCode += "\n";
					assemblyCode += "continue_" + to_string(conditionCount) + ":\n";  // Метка продолжения программы
					conditionCount++;
				}

				break;
			}
			case 'p':   // Если текущая лексема - print
			{
				if (lextable.table[i + 1].idxTI != -1) {
					if (idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::LINE) {
						assemblyCode += "    push offset " + idtable.table[lextable.table[i + 1].idxTI].id + "\n";
						assemblyCode += "    call outstr\n";
					}
					else if (idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::UBYTE ||
						idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::LOGIC) {
						assemblyCode += "    mov al, " + idtable.table[lextable.table[i + 1].idxTI].id + "\n";
						assemblyCode += "    movzx eax, al\n";
						assemblyCode += "    push eax\n";
						assemblyCode += "    call outint\n";
					}
					else if (idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::NUMBER) {
						assemblyCode += "    push " + idtable.table[lextable.table[i + 1].idxTI].id + "\n";
						assemblyCode += "    call outint\n";
					}
				}
				break;
			}
			case 'r':  // Если текущая лексема - revert
			{
				if (inFunction && functionName != "main") {
					if (lextable.table[i + 1].idxTI != -1) {
						if (idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::LINE) {
							assemblyCode += "    mov eax, offset " + idtable.table[lextable.table[i + 1].idxTI].id + "\n";
						}
						else if (idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::NUMBER) {
							assemblyCode += "    mov eax, " + idtable.table[lextable.table[i + 1].idxTI].id + "\n";
						}
						else if (idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::UBYTE ||
							idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::LOGIC) {
							assemblyCode += "    mov al, " + idtable.table[lextable.table[i + 1].idxTI].id + "\n";
						}
					}
					assemblyCode += "    ret\n";   // Возвращаем значение

					if (!functionName.empty()) {
						assemblyCode += functionName + " endp\n\n";   // Завершаем процедуру
					}
				}

				if (functionName == "main") {   // Если заканчивается main
					if (lextable.table[i + 1].idxTI != -1) {
						// Завершаем процесс с определённым кодом
						assemblyCode += "    push " + to_string(idtable.table[lextable.table[i + 1].idxTI].value.vint) + "\n";
						assemblyCode += "    call ExitProcess\n";
					}
					assemblyCode += "main endp\n\n";   // Завершаем процедуру main
					assemblyCode += "end main";      // Завершаем программу
				}

				functionName.clear();
				inFunction = false;

				break;
			}
			}
		}

		ofstream asmFile("generatedCode.asm");   // Открываем файл для записи

		asmFile << assemblyCode;   // Записываем код в файл

		asmFile.close();   // Закрываем файл

		cout << "Генерация кода проведена успешно." << endl << endl;

		cout << "Код на языке Ассемблер:" << endl;
		cout << assemblyCode << endl << endl << endl;
	}
}