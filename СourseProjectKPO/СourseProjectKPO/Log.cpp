#include "stdafx.h"

namespace Log
{
	// Функция для получения структуры LOG и открытия файла для записи
	LOG getlog(wchar_t logfile[])
	{
		LOG temp; // Создаем временную структуру LOG
		char* outFile = new char[wcslen(logfile) + 1]; // Выделяем память для имени файла
		wcstombs_s(NULL, outFile, wcslen(logfile) + 1, logfile, wcslen(logfile) + 1); // Преобразуем имя файла из wchar_t в char
		temp.stream = new std::ofstream; // Создаем новый поток для записи в файл
		temp.stream->open(outFile); // Открываем файл для записи
		if (!temp.stream->is_open()) // Если файл не открыт
		{
			ERROR_THROW(112); // Генерируем ошибку с кодом 112
		}
		wcscpy_s(temp.logfile, logfile); // Копируем имя файла в структуру LOG
		return temp; // Возвращаем структуру LOG
	};

	// Функция для записи строки в лог, принимающая строку в формате char
	void WriteLine(LOG log, char* c, ...)
	{
		char** p = &c; // Указатель на строку

		while (*p != "") // Пока строка не пустая
		{

			(*log.stream) << *p; // Записываем строку в лог
			p += 1; // Переходим к следующей строке
		}
	};

	// Функция для записи строки в лог, принимающая строку в формате wchar_t
	void WriteLine(LOG log, wchar_t* c, ...)
	{
		wchar_t** p = &c; // Указатель на строку
		char buffer[50]; // Буфер для преобразования строки

		while (*p != L"") // Пока строка не пустая
		{
			wcstombs(buffer, *p, sizeof(buffer)); // Преобразуем строку из wchar_t в char
			(*log.stream) << buffer; // Записываем строку в лог
			p += 1; // Переходим к следующей строке
		}
	};

	// Функция для записи времени и заголовка лога
	void WriteLog(LOG log)
	{
		char buffer[PARM_MAX_SIZE]; // Буфер для хранения времени

		time_t rawtime; // Переменная для хранения текущего времени
		struct tm* timeinfo; // Структура для хранения времени в формате человеко-читаемого вида

		time(&rawtime); // Получаем текущее время
		timeinfo = localtime(&rawtime); // Преобразуем время в локальное время

		strftime(buffer, PARM_MAX_SIZE, "%d.%m.%Y %H:%M:%S", timeinfo); // Преобразуем время в строковый формат
		(*log.stream) << "\n--— Протокол —— \n" << buffer << " —— \n"; // Записываем время и заголовок в лог
	};

	// Функция для записи параметров, переданных через структуру Parm::PARM
	void WriteParm(LOG log, Parm::PARM parm)
	{
		char inInfo[PARM_MAX_SIZE]; // Буфер для входного файла
		char outInfo[PARM_MAX_SIZE]; // Буфер для выходного файла
		char logInfo[PARM_MAX_SIZE]; // Буфер для лог-файла

		wcstombs(inInfo, parm.in, sizeof(inInfo)); // Преобразуем входной файл из wchar_t в char
		wcstombs(outInfo, parm.out, sizeof(outInfo)); // Преобразуем выходной файл из wchar_t в char
		wcstombs(logInfo, parm.log, sizeof(logInfo)); // Преобразуем лог-файл из wchar_t в char

		(*log.stream) << "--— Аргументы —— \n" // Записываем аргументы в лог
			<< " -in: " << inInfo << "\n" // Записываем входной файл
			<< " -out: " << outInfo << "\n" // Записываем выходной файл
			<< " -log: " << logInfo << "\n"; // Записываем лог-файл
	};

	// Функция для записи информации о входных данных, переданных через структуру In::IN
	void WriteIn(LOG log, In::IN in)
	{
		(*log.stream) << "--— Параметры —— \n" // Заголовок раздела с параметрами
			<< "Количество символов: " << in.size << "\n" // Записываем количество символов
			<< "Строк: " << in.lines << "\n" // Записываем количество строк
			<< "Пропущено: " << in.ignor << "\n"; // Записываем количество пропущенных символов
	};

	// Функция для записи ошибки, переданной через структуру Error::ERROR
	void WriteError(LOG log, Error::ERROR error)
	{
		if (error.id > 120) {
			if (error.inext.line != -1) // Если строка ошибки известна
			{
				*log.stream << "\n\nОшибка в строке:\t" << error.inext.buff << std::endl; // Записываем строку с ошибкой
				*log.stream << "Строка: " << error.inext.line << " Позиция: " << error.inext.col << std::endl; // Записываем строку и позицию ошибки
			}
			*log.stream << "\n\nОшибка " << error.id << ": " << error.message << std::endl; // Записываем код и сообщение об ошибке
		}
	}

	// Функция для закрытия лог-файла
	void Close(LOG log)
	{
		log.stream->close(); // Закрываем файл
	}

	// Функция для записи таблицы лексем, переданной через структуру LT::LexTable
	void WriteLexTable(LOG log, LT::LexTable& lextable)
	{
		int currentLine = 0;  // Инициализируем переменную для хранения текущей строки
		bool currentLineChange = true;
		*log.stream << "\n\nТаблица Лексем:\n"; // Заголовок таблицы лексем
		for (int i = 0; i < lextable.size; i++) // Цикл по лексемам
		{
			if (lextable.table[i].sn != currentLine) // Если строка лексемы изменилась
			{
				*log.stream << '\n';  // Делаем перенос строки
				currentLine = lextable.table[i].sn; // Обновляем текущую строку
				currentLineChange = true;
			}
			if (currentLine + 1 < 10 && currentLineChange == true) {
				*log.stream << "0" << currentLine + 1 << ' ';
				currentLineChange = false;
			}
			else if (currentLineChange == true) {
				*log.stream << currentLine + 1 << ' ';
				currentLineChange = false;
			}
			*log.stream << lextable.table[i].lexema; // Записываем лексему в лог
		}
	}

	// Функция для записи таблицы идентификаторов в файл
	void WriteIdtable(LOG log, IT::IdTable idtable) {
		*(log.stream) << "\n"; // Вывод пустой строки для разделения

		*(log.stream) << "\n\nТаблица идентификаторов:\n"; // Вывод заголовка таблицы идентификаторов

		/*  //Вывод заголовков столбцов таблицы идентификаторов с выравниванием по левому краю и заданной шириной
		*(log.stream) << std::left << std::setw(20) << "Index"
			<< std::setw(20) << "Index FirstLE"
			<< std::setw(20) << "Identifier"
			<< std::setw(20) << "Function"
			<< std::setw(10) << "Type"
			<< std::setw(30) << "Value"
			<< std::setw(25) << "Function Name" << "\n";*/

		*(log.stream) << std::setfill(' '); // Установка заполнителя пробелами для форматирования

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
			*(log.stream) << std::left << std::setw(20) << "Index"
				<< std::setw(20) << "IdxfirstLE"
				<< std::setw(15) << "ID"
				<< std::setw(15) << "Opt"
				<< std::setw(10) << "Type";

			// Если идентификатор не является функцией, вывод дополнительных полей
			if (idtable.table[i].idtype != IT::F) {
				if (idtable.table[i].iddatatype == IT::NUMBER) {
					*(log.stream) << std::setw(15) << "NumberValue"; // Вывод заголовка для Number
				}
				else if (idtable.table[i].iddatatype == IT::LINE) {
					*(log.stream) << std::setw(15) << "LineValue"; // Вывод заголовка для типа Line
				}
				else if (idtable.table[i].iddatatype == IT::UBYTE) {
					*(log.stream) << std::setw(15) << "UbyteValue"; // Вывод заголовка для типа Ubyte
				}
				else if (idtable.table[i].iddatatype == IT::LOGIC) {
					*(log.stream) << std::setw(15) << "LogicValue"; // Вывод заголовка для типа Logic
				}
			}
			else {
				*(log.stream) << std::setw(15) << "-"; // Если функция, вывод дефиса вместо значения
			}

			*(log.stream) << std::setw(30) << "Option Name" << "\n"; // Вывод заголовка для имени функции

			// Вывод данных текущей строки таблицы идентификаторов с выравниванием и заданной шириной
			*(log.stream) << std::left << std::setw(20) << i // Вывод индекса
				<< std::setw(20) << idtable.table[i].idxfirstLE // Вывод индекса первого элемента лексической таблицы
				<< std::setw(15) << idtable.table[i].id // Вывод идентификатора
				<< std::setw(15) << idtable.table[i].fun // Вывод функции
				<< std::setw(10) << type; // Вывод типа данных

			if (idtable.table[i].idtype != IT::F) { // Если идентификатор не является функцией
				if (idtable.table[i].iddatatype == IT::NUMBER || idtable.table[i].iddatatype == IT::UBYTE) {
					*(log.stream) << std::setw(15) << idtable.table[i].value.vint; // Вывод целочисленного значения
				}
				else if (idtable.table[i].iddatatype == IT::LINE) {
					if (idtable.table[i].value.vstr.empty()) {
						*(log.stream) << std::setw(15) << "\"\""; // Вывод строкового значения
					}
					else {
						*(log.stream) << std::setw(15) << idtable.table[i].value.vstr; // Вывод строкового значения
					}
				}
				else if (idtable.table[i].iddatatype == IT::LOGIC) {
					*(log.stream) << std::setw(15) << idtable.table[i].value.vbool; // Вывод логического значения
				}
			}
			else {
				*(log.stream) << std::setw(15) << "-"; // Если функция, вывод дефиса вместо значения
			}

			*(log.stream) << std::setw(30) << idtable.table[i].functionname << "\n"; // Вывод имени функции
		}

		*(log.stream) << '\n'; // Вывод пустой строки для завершения вывода
	}

};
