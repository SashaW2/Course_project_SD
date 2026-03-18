#include "stdafx.h"

namespace SA {
	bool checkRevert(string revertType, string functionType) {   // Функция для проверки соответствия типа функции и возвращаемого значения
		if (revertType == functionType) {
			return true;
		}
		return false;
	}

	bool checkFunctionName(string functionName) {  // Функция для проверки не соответствия названия функции библиотечным
		if (functionName == LIB_FUNCTION1 ||       // Если название функции совпадает с библиотечной
			functionName == LIB_FUNCTION2 ||
			functionName == LIB_FUNCTION3 || 
			functionName == LIB_FUNCTION4 || 
			functionName == LIB_FUNCTION5) {
			return false;
		}
		return true;
	}

	bool checkRecursion(string functionName, string calledFunctionName) {    // Функция для проверки на рекурсию
		if (functionName == calledFunctionName) {
			return true;
		}
		return false;
	}

	bool checkFieldOfView(IT::Entry id, string fieldOfView) {
		if (id.fun != fieldOfView) {
			return false;
		}
	}

	bool checkValue(IT::Entry value) {
		if (value.iddatatype == IT::NUMBER) {
			if (value.value.vint < INT_MIN || value.value.vint > INT_MAX) {
				return false;
			}
		}
		else if (value.iddatatype == IT::LINE) {
			if (value.value.vstr.size() > 255) {
				throw ERROR_THROW(314);
			}
		}
		return true;
	}

	void semantic_analysis(LT::LexTable& lextable, IT::IdTable idtable) {
		bool mainFlag = false;             // Флаг для проверки наличия точки входа в программе
		string functionNameAndType = "";   // Переменная для запоминания имени функции и типа возвращаемого значения
		vector<string> functions;          // Вектор для хранения объевленных функций
		string parametrsTypes = "";        // Строка для хранения типов параметров функции
		string fieldOfView = "";           // Строка для хранения текущей области видимости
		bool operation = false;            // Переменная для отслеживания наличия операций в выражении
		string libfun1 = LIB_FUNCTION1;    // Сохраняем название функции
		libfun1 += "_line_line";           // Сохраняем параметры, которые принимает функуция
		string libfun2 = LIB_FUNCTION2;
		libfun2 += "_line_line";
		string libfun3 = LIB_FUNCTION3;
		libfun3 += "_number";
		string libfun4 = LIB_FUNCTION4;
		libfun4 += "_number_number";
		string libfun5 = LIB_FUNCTION5;
		libfun5 += "_number_number";
		functions.push_back(libfun1);   // Добавляем библиотечные функции как уже объявленные по умолчанию
		functions.push_back(libfun2);
		functions.push_back(libfun3);
		functions.push_back(libfun4);
		functions.push_back(libfun5);

		for (int i = 0; i < lextable.size; i++) {     // Итерируемся по таблице лексем
			switch (lextable.table[i].lexema) {       // Получаем лексему из таблицы лексем
			case 'f':    // Если текущая лексема - это функция
			{
				if (idtable.table[lextable.table[i + 1].idxTI].functionname != "" && idtable.table[lextable.table[i + 1].idxTI].idtype == IT::F) {
					functionNameAndType = idtable.table[lextable.table[i + 1].idxTI].functionname + "_";
					fieldOfView = idtable.table[lextable.table[i + 1].idxTI].functionname;
					if (idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::IDDATATYPE::NUMBER) {
						functionNameAndType += "number";
					}
					else if (idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::IDDATATYPE::LINE) {
						functionNameAndType += "line";
					}
					else if (idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::IDDATATYPE::LOGIC) {
						functionNameAndType += "logic";
					}
					else if (idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::IDDATATYPE::UBYTE) {
						functionNameAndType += "ubyte";
					}
					else {
						throw ERROR_THROW(300);
					}
				}
				else {
					throw ERROR_THROW(300);
				}

				if (!checkFunctionName(idtable.table[lextable.table[i + 1].idxTI].id)) {   // Если мы нашли объявление библиотечной функции
					throw ERROR_THROW(303);
				}

				break;
			}

			case 'm':   // Если текущая лексема - main
			{
				mainFlag = true;
				functionNameAndType += "main_number";
				fieldOfView = "main";
				break;
			}

			case 'r':    // Если текущая лексема - revert
			{
				if (lextable.table[i + 1].lexema == 'l') {
					if (!checkValue(idtable.table[lextable.table[i + 1].idxTI])) {
						throw ERROR_THROW(309);
					}
				}

				if (lextable.table[i + 1].idxTI == -1) {
					throw ERROR_THROW(307);
				}

				if (fieldOfView == "main") {
					if (lextable.table[i + 1].lexema == 'i') {
						throw ERROR_THROW(317);
					}
					else {
						if (!(idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::UBYTE ||
							idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::NUMBER)) {
							throw ERROR_THROW(317);
						}
					}
				}

				string revertType = "";
				if (idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::IDDATATYPE::NUMBER) {
					revertType += "number";
				}
				else if (idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::IDDATATYPE::LINE) {
					revertType += "line";
				}
				else if (idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::IDDATATYPE::LOGIC) {
					revertType += "logic";
				}
				else if (idtable.table[lextable.table[i + 1].idxTI].iddatatype == IT::IDDATATYPE::UBYTE) {
					revertType += "ubyte";
				}
				else {
					throw ERROR_THROW(300);
				}

				string buff;   // Извлечение типа возвращаемоего значения из строки
				size_t lastUnderscorePos = functionNameAndType.rfind("_");
				if (lastUnderscorePos != std::string::npos)
				{
					buff = functionNameAndType.substr(lastUnderscorePos + 1);
				}

				if (buff == "number" && revertType == "ubyte") {     // Приведение типа ubyte к number
					revertType = "number";
					idtable.table[lextable.table[i + 1].idxTI].iddatatype = IT::IDDATATYPE::NUMBER;
				}

				if (!checkRevert(revertType, buff)) {
					throw ERROR_THROW(301);
				}

				functionNameAndType.clear();
				fieldOfView.clear();
				break;
			}

			case 'i':   // Если текущая лексема - идентификатор
			{
				if (lextable.table[i].idxTI != -1) {
					if (idtable.table[lextable.table[i].idxTI].idtype == IT::P &&
						idtable.table[lextable.table[i].idxTI].idxfirstLE == i) {    // Если это параметр функции
						while (lextable.table[i].lexema != ')') {   // Пока мы не встретили закрывающуюся скобку
							if (lextable.table[i].idxTI != -1 && idtable.table[lextable.table[i].idxTI].idtype == IT::P) {   // Если это параметр и он определён
								// Сохраняем тип всех параметров
								if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::IDDATATYPE::NUMBER) {
									parametrsTypes += "_number";
								}
								else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::IDDATATYPE::LINE) {
									parametrsTypes += "_line";
								}
								else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::IDDATATYPE::LOGIC) {
									parametrsTypes += "_logic";
								}
								else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::IDDATATYPE::UBYTE) {
									parametrsTypes += "_ubyte";
								}
								else {
									throw ERROR_THROW(300);
								}
							}
							i++;   // Переходим на следующую лексему
						}
						string fun = "";   // Переменная для добавления функции в вектор объявленных функций
						fun += idtable.table[lextable.table[i - 1].idxTI].fun;   // Сохраняем имя функции
						fun += parametrsTypes;   // Сохраняем типы параметров этой функции
						functions.push_back(fun);   // Добавляем функцию как объявленную

						parametrsTypes.clear();
					}

					break;
				}

				if (lextable.table[i].idxTI == -1) {
					throw ERROR_THROW(307);
				}
				else if (idtable.table[lextable.table[i].idxTI].functionname.empty() &&
					lextable.table[i - 1].lexema != 'r') {
					if (!checkFieldOfView(idtable.table[lextable.table[i].idxTI], fieldOfView)) {
						throw ERROR_THROW(308);
					}
				}

				break;
			}

			case '=':
			{
				LT::Entry leftLex = lextable.table[i - 1];   // Сохраняем левую часть выражения

				if (leftLex.idxTI == -1) {     // Если левая часть выражения не определена, вызываем исключение
					throw ERROR_THROW(307);
				}

				i++;   // Переходим на следующую лексему
				bool operation = false;  // Флаг для поиска операций в выражении
				while (lextable.table[i].lexema != ';') {    // Пока не дошли до конца выражения
					if (lextable.table[i].lexema == '№') {
						continue;
					}
					if (lextable.table[i].lexema == '#') {      // Если это вызов функции
						i++;
						string calledFunction;   // Переменная для хранения функции
						bool funFlag = false;    // Флаг для отслеживания, нашли мы функцию или нет
						int ind = 0;
						for (int j = 0; j < functions.size(); j++) {   // Находим нужную нам объявленную функцию
							string funName;
							calledFunction = functions[ind];
							size_t pos = calledFunction.find('_');
							if (pos != std::string::npos) {
								funName = calledFunction.substr(0, pos);
							}
							if (funName == lextable.table[i].comm) {
								if (checkRecursion(fieldOfView, funName)) {
									throw ERROR_THROW(305);
								}
								for (int k = 0; k < idtable.size; k++) {
									if (lextable.table[i].comm == LIB_FUNCTION1 ||
										lextable.table[i].comm == LIB_FUNCTION2 ||
										lextable.table[i].comm == LIB_FUNCTION3 ||
										lextable.table[i].comm == LIB_FUNCTION4 ||
										lextable.table[i].comm == LIB_FUNCTION5) {
										break;
									}
									if (lextable.table[i].comm == idtable.table[k].functionname) {
										lextable.table[i].idxTI = k;
										break;
									}
								}

								if (funName == LIB_FUNCTION1 || funName == LIB_FUNCTION2) {
									if (operation) {
										throw ERROR_THROW(311);
									}
									if (idtable.table[leftLex.idxTI].iddatatype != IT::LINE) {
										throw ERROR_THROW(310);
									}
									funFlag = true;
									i++;
									break;
								}
								else if (lextable.table[i].comm == LIB_FUNCTION3) {
									if (operation) {
										throw ERROR_THROW(310);
									}
									if (idtable.table[leftLex.idxTI].iddatatype != IT::LOGIC) {
										throw ERROR_THROW(310);
									}
									funFlag = true;
									i++;
									break;
								}
								else if (funName == LIB_FUNCTION4 || funName == LIB_FUNCTION5) {
									if (idtable.table[leftLex.idxTI].iddatatype != IT::NUMBER) {
										throw ERROR_THROW(310);
									}
									funFlag = true;
									i++;
									break;
								}
								else {
									if (lextable.table[i].idxTI != -1) {
										if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::IDDATATYPE::NUMBER) {
											if (idtable.table[leftLex.idxTI].iddatatype != IT::NUMBER) {
												throw ERROR_THROW(310);
											}
											funFlag = true;
											i++;
											break;
										}
										else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::IDDATATYPE::LINE) {
											if (operation) {
												throw ERROR_THROW(311);
											}
											if (idtable.table[leftLex.idxTI].iddatatype != IT::LINE) {
												throw ERROR_THROW(310);
											}
											funFlag = true;
											i++;
											break;
										}
										else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::IDDATATYPE::LOGIC) {
											if (operation) {
												throw ERROR_THROW(311);
											}
											if (idtable.table[leftLex.idxTI].iddatatype != IT::LOGIC) {
												throw ERROR_THROW(310);
											}
											funFlag = true;
											i++;
											break;
										}
										else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::IDDATATYPE::UBYTE) {
											if (idtable.table[leftLex.idxTI].iddatatype == IT::LINE ||
												idtable.table[leftLex.idxTI].iddatatype == IT::LOGIC) {
												throw ERROR_THROW(310);
											}
											funFlag = true;
											i++;
											break;
										}
										else {
											throw ERROR_THROW(307);
										}
									}
									else {
										throw ERROR_THROW(300);
									}
								}
							}
							ind++;
						}
						// Если функция до этого не была объявлена, выбрасываем исключение
						if (!funFlag) {
							throw ERROR_THROW(304);
						}

						vector<string> paramTypes;  // Вектор для хранения типов параметров
						size_t start = calledFunction.find('_') + 1;  // Начальная позиция первого параметра

						while (start != string::npos) {
							size_t end = calledFunction.find('_', start);
							if (end == string::npos) {
								paramTypes.push_back(calledFunction.substr(start));
								break;
							}
							else {
								paramTypes.push_back(calledFunction.substr(start, end - start));
								start = end + 1;
							}
						}

						ind = 0;
						while (lextable.table[i].lexema != '#') {   // Пока не дошли до конца вызова функции
							if (lextable.table[i].lexema == 'i') {
								if (lextable.table[i].idxTI == -1) {
									throw ERROR_THROW(307);
								}
								else {
									if (!checkFieldOfView(idtable.table[lextable.table[i].idxTI], fieldOfView)) {
										throw ERROR_THROW(308);
									}
								}
							}
							if (lextable.table[i].lexema == 'l') {
								if (!checkValue(idtable.table[lextable.table[i].idxTI])) {
									throw ERROR_THROW(309);
								}
							}
							if (lextable.table[i].lexema == 'i' || lextable.table[i].lexema == 'l') {
								if (lextable.table[i].idxTI != -1) {
									string type;
									if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::IDDATATYPE::NUMBER) {
										type = "number";
									}
									else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::IDDATATYPE::LINE) {
										type = "line";
									}
									else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::IDDATATYPE::LOGIC) {
										type = "logic";
									}
									else if (idtable.table[lextable.table[i].idxTI].iddatatype == IT::IDDATATYPE::UBYTE) {
										if (lextable.table[i].lexema == 'l') {
											if (paramTypes[ind] == "number") {
												idtable.table[lextable.table[i].idxTI].iddatatype = IT::IDDATATYPE::NUMBER;
												type = "number";
											}
											else {
												type = "ubyte";
											}
										}
										else {
											type = "ubyte";
										}
									}
									else {
										throw ERROR_THROW(300);
									}

									if (ind >= paramTypes.size()) {
										throw ERROR_THROW(306);
									}
									if (type != paramTypes[ind]) {
										throw ERROR_THROW(306);
									}
									ind++;
								}
							}
							i++;
						}
						if (ind != paramTypes.size()) {
							throw ERROR_THROW(306);
						}
						i++;
					}

					if (isOperation(lextable.table[i].lexema)) {
						operation = true;
						if (operation && idtable.table[leftLex.idxTI].iddatatype != IT::NUMBER &&
							idtable.table[leftLex.idxTI].iddatatype != IT::UBYTE) {
							throw ERROR_THROW(311);
						}
					}

					if (lextable.table[i].lexema == 'i' || lextable.table[i].lexema == 'l') {
						if (lextable.table[i].comm == LIB_FUNCTION4 ||
							lextable.table[i].comm == LIB_FUNCTION5) {
							;
						}
						else if (lextable.table[i].idxTI != -1) {
							if (operation && (idtable.table[lextable.table[i].idxTI].iddatatype == IT::LINE ||
								idtable.table[lextable.table[i].idxTI].iddatatype == IT::LOGIC)) {
								throw ERROR_THROW(311);
							}

							if (lextable.table[i].lexema == 'l') {
								if (!checkValue(idtable.table[lextable.table[i].idxTI])) {
									throw ERROR_THROW(309);
								}
							}

							// Если тип левой части выражения и правой не совпадает
							if (idtable.table[leftLex.idxTI].iddatatype != idtable.table[lextable.table[i].idxTI].iddatatype &&
								(lextable.table[i].lexema == 'i' || lextable.table[i].lexema == 'l')) {
								// Если слева - number, справа - ubyte
								if (idtable.table[leftLex.idxTI].iddatatype == IT::NUMBER &&
									idtable.table[lextable.table[i].idxTI].iddatatype == IT::UBYTE) {
									;   // Ничего не делаем
								}
								else {
									throw ERROR_THROW(310);
								}
							}
						}
						else {
							throw ERROR_THROW(300);
						}
					}

					if (lextable.table[i].lexema != ';' && lextable.table[i].lexema != '#') i++;
				}

				operation = false;
				break;
			}
			case 'p':
			{
				if (lextable.table[i + 1].lexema == 'l') {
					if (!checkValue(idtable.table[lextable.table[i + 1].idxTI])) {
						throw ERROR_THROW(309);
					}
				}

				if (lextable.table[i + 1].lexema == 'i') {
					if (lextable.table[i + 1].idxTI == -1) {
						throw ERROR_THROW(307);
					}
				}

				break;
			}
			case 'w':
			{
				if (lextable.table[i + 2].idxTI != -1) {
					if (idtable.table[lextable.table[i + 2].idxTI].iddatatype != IT::LOGIC) {
						throw ERROR_THROW(315);
					}
				}
				else {
					throw ERROR_THROW(307);
				}
			}
			}
		}
		if (!mainFlag) {    // Если в программе нет точки входа, выбрасываем исключение
			throw ERROR_THROW(302);
		}

		std::cout << "\n\nИзменённая таблица лексем после семантического анализа:\n";
		std::cout << std::setfill(' ');

		for (int i = 0; i < lextable.size; i++) // Цикл по всем элементам лексической таблицы
		{
			(std::cout) << i << '\t' << "SN: " << lextable.table[i].sn << ", " // Вывод индекса и серийного номера
				<< "IdxTI: " << lextable.table[i].idxTI << ", " // Вывод индекса таблицы идентификаторов
				<< "Lexema: " << lextable.table[i].lexema << std::endl; // Вывод лексемы и переход на новую строку
		}

		std::cout << "\n\n"; // Вывод пустой строки для разделения

		cout << "Семантический анализ был проведён успешно.\n\n";
	}
}