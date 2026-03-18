#pragma once

#define LEXEMA_FIXSIZE 1	// Фиксированный размер лексемы
#define LT_MAXSIZE 4096		// Максимальный размер таблицы лексем
#define LT_TI_NULLIDX 0xffffffff	// Нет записи в таблице идентификаторов
#define LEX_NUMBER		't'	// Лексема для целых чисел (2 байта)
#define LEX_LINE		't'	// Лексема для строк (1 байт)
#define LEX_UBYTE       't' // Лексема для беззнаковых целых чисел (1 байт)
#define LEX_LOGIC       't' // Лексема для логичесих переменных (1 байт)
#define LEX_LITERAL		'l'	// Лексема для литералов
#define LEX_ID			'i'	// Лексема для идентификаторов
#define LEX_OPTION 	    'f'	// Лексема для функций
#define LEX_MAINOPT	    'm'	// Лексема для главной функции
#define LEX_CREATE		'c'	// Лексема для объявлений
#define LEX_REVERT		'r'	// Ключевое слово revert
#define LEX_PRINT		'p'	// Ключевое слово print
#define LEX_WHEN        'w' // Ключевое слово when
#define LEX_DO          'd' // Ключевое слово do
#define LEX_SEMICOLON	';'	// ;
#define LEX_COMMA		','	// ,
#define LEX_LEFTBRACE	'{'	// {
#define LEX_RIGHTBRACE	'}'	// }
#define LEX_LEFTHESIS	'('	// (
#define LEX_RIGHTHESIS	')'	// )
#define LEX_PLUS		'+'	// +
#define LEX_MINUS		'-'	// -
#define LEX_STAR		'*'	// *
#define LEX_DIRSLASH	'/'	// /
#define LEX_PERCENT     '%' // %
#define LEX_LOGIC_AND   '&' // &
#define LEX_LOGIC_OR    '|' // |
#define LEX_LOGIC_NO    '~' // ~
#define LEX_RAV			'='	// =
#define LIB_FUNCTION1 "concatstr"
#define LIB_FUNCTION2 "copystr"
#define LIB_FUNCTION3 "isnegative"
#define LIB_FUNCTION4 "getsum"
#define LIB_FUNCTION5 "getmax"

namespace LT	// Пространство имен для таблицы лексем
{
	struct Entry	// Структура для представления записи в таблице лексем
	{
		unsigned char lexema;	/// Лексема
		int sn;			/// Номер строки в исходном коде
		int idxTI;		/// Индекс в таблице идентификаторов или LT_TI_NULLIDX
		std::string comm{};
	};

	struct LexTable		// Структура для таблицы лексем
	{
		int maxsize;	/// Максимальный размер таблицы < LT_MAXSIZE
		int size;		/// Текущий размер таблицы < maxsize
		Entry* table;	/// Массив записей таблицы лексем
	};

	LexTable Create( // Создать таблицу лексем
		int size	/// Размер таблицы лексем < LT_MAXSIZE
	);
	void Add(				// Добавить запись в таблицу лексем
		LexTable& lextable, /// Ссылка на таблицу лексем
		Entry entry			/// Запись для добавления
	);

	Entry GetEntry(			// Получить запись из таблицы лексем по индексу
		LexTable& lextable,	/// Ссылка на таблицу лексем
		int n				/// Индекс записи
	);

	void Clear(Entry& entry);  // Очистить запись

	void Delete(LexTable& lextable); // Удалить таблицу лексем (освободить память)
};

