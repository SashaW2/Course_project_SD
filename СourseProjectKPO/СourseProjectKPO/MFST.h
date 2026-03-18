#pragma once
#include "stdafx.h"

class MFSTSTSTACK : public std::stack<short> {   // Стек автомата
public:
	using std::stack<short>::c;
};

#define MFST_DIAGN_MAXSIZE 2*ERROR_MAXSIZE_MESSAGE
#define MFST_DIAGN_NUMBER 3

static int FST_TRACE_n = -1;
static char rbuf[205], sbuf[205], lbuf[1024];


#define MFST_TRACE_START *(log.stream) << setw(4) << left << "Шаг" << ":" \
                             << setw(20) << left << " Правило" \
                             << setw(20) << left << " Входная лента" \
                             << setw(20) << left << " Стек" \
                             << endl;

#define MFST_TRACE1		 *(log.stream)<< std::setw(4)<<std::left<<++FST_TRACE_n<<": "\
								  << std::setw(20)<<std::left<<rule.getCRule(rbuf,nrulechain)\
								  << std::setw(30)<<std::left<<getCLenta(lbuf,lenta_position)\
								  << std::setw(20)<<std::left<<getCSt(sbuf)\
								  << std::endl;

#define MFST_TRACE2		 *(log.stream)<< std::setw(4)<<std::left<<FST_TRACE_n<<": "\
								  << std::setw(20)<<std::left<<" "\
								  << std::setw(30)<<std::left<<getCLenta(lbuf,lenta_position)\
								  << std::setw(20)<<std::left<<getCSt(sbuf)\
								  << std::endl;

#define MFST_TRACE3		 *(log.stream)<< std::setw(4)<<std::left<<++FST_TRACE_n<<": "\
								  << std::setw(20)<<std::left<<" "\
								  << std::setw(30)<<std::left<<getCLenta(lbuf,lenta_position)\
								  << std::setw(20)<<std::left<<getCSt(sbuf)\
								  << std::endl;

#define MFST_TRACE4(c)		*(log.stream)<<std::setw(4)<<std::left << ++FST_TRACE_n << ": "<<std::setw(20)<< std::left <<c<<std::endl;
#define MFST_TRACE5(c)		*(log.stream)<<std::setw(4)<<std::left << FST_TRACE_n << ": "<<std::setw(20)<< std::left <<c<<std::endl;
#define MFST_TRACE6(c,k)	*(log.stream)<<std::setw(4)<<std::left << FST_TRACE_n << ": "<<std::setw(20)<< std::left << c << k <<std::endl;
#define MFST_TRACE7			*(log.stream)<<std::setw(4)<<std::left << state.lenta_position << ": "\
							<<std::setw(20)<< std::left << rule.getCRule(rbuf,state.nrulechain)\
							<<std::endl;

namespace MFST
{
	struct MfstState              // Состояние автомата (для сохранения)
	{
		short lenta_position;     // Позиция на ленте
		short nrule;              // Номер текущего правила
		short nrulechain;         // Номер текущей цепочки, текущего правила
		MFSTSTSTACK st;           // Стек автомата
		MfstState();
		MfstState(
			short pposition,      // Позиция на ленте
			MFSTSTSTACK pst,      // Стек автомата
			short pnrulechain     // Номер текущей цепочки, текущего правила
		);
		MfstState(
			short pposition,      // Позиция на ленте
			MFSTSTSTACK pst,      // Стек автомата
			short pnrule,         // Номер текущего правила
			short pnrulechain     // Номер текущей цепочки, текущего правила
		);
	};
	class MFSTSTATE : public std::stack<MfstState> {    // Стек автомата
	public:
		using std::stack<MfstState>::c;
	};

	struct Mfst     // Магазинный автомат
	{
		enum RC_STEP {          // Код возварата функции step
			NS_OK,              // Найдено правило и цепочка, цепочка записана в стек 
			NS_NORULE,          // Не найдено правило грамматики (ошибка в грамматике)
			NS_NORULECHAIN,     // Не найдена подходящая цепочка правила (ошибка в исходном коде) 
			NS_ERROR,           // Неизвесный нетерминальный символ грамматики
			TS_OK,              // Тек. символ ленты == вершине стека, продвинулась лента, рор стека
			TS_NOK,             // Тек. символ ленты != вершине стека, восстановлено состояние
			LENTA_END,          // Текущая позиция ленты >= lenta_size
			SURPRISE            // Неожиданный код возврата (ошибка в step)
		};

		struct MfstDiagnosis     // Диагностика
		{
			short lenta_position;          // Позиция на ленте
			RC_STEP rc_step;               // Код завершения шага
			short nrule;                   // Номер правила
			short nrule_chain;             // Номер цепочки правила
			MfstDiagnosis();
			MfstDiagnosis(                 // Диагностика
				short plenta_position,     // Позиция на ленте
				RC_STEP prc_step,          // Код завершения шага
				short pnrule,              // Номер правила
				short pnrule_chain         // Номер цепочки правила
			);
		} diagnosis[MFST_DIAGN_NUMBER];    // Последние самые глубокие сообщения

		GRBALPHABET* lenta;       // Перекодированная (TS/NS) лента (из LEX)
		short lenta_position;     // Текущая позиция на ленте
		short nrule;              // Номер текущего правила
		short nrulechain;         // Номер текущей цепочки, текущего правила
		short lenta_size;         // Размер ленты
		GRB::Greibach greibach;   // Грамматика Грейбах
		LT::LexTable lex;             // Результат работы лексического анализатора
		MFSTSTSTACK st;           // Стек автомата
		MFSTSTATE storestate;     // Стек для сохранения состояний
		Log::LOG log;             // Переменная для записи трассировки в файл

		Mfst();
		Mfst(
			LT::LexTable plex,                // Результат работы лексического анализатора
			GRB::Greibach pgreibach,          // Грамматика Грейбах
			Log::LOG log                      // Лог-файл
		);
		char* getCSt(char* buf);                   // Получить содержимое стека
		char* getCLenta(char* buf, short pos, short n = 25);   // Лента: n символов c pos
		char* getDiagnosis(short n, char* buf);    // Получить n-ую строку диагностики или 0x00
		bool savestate();               // Сохранить состояние автомата
		bool reststate();               // Восстановсить состояние автомата
		bool push_chain(                // Поместить цепочку правила в стек
			GRB::Rule::Chain chain      // цепочка правила
		);
		RC_STEP step();                 // Выполнить шаг автомата
		bool start();                   // Запустить автомат
		bool savediagnosis(
			RC_STEP pprc_step           // Код завершения шага
		);
		void printrules();              // Вывести последовательность правил

		struct Deducation            // Вывод
		{
			short size;              // Количество шагов в выводе
			short* nrules;           // Номера правил грамматики
			short* nrulechain;       // Номера цепочек правил грамматики (nrules)
			Deducation() { size = 0; nrules = 0; nrulechain = 0; };
		} deducation;
		bool savededucation();       // Сохранить дерево вывода
	};
}
