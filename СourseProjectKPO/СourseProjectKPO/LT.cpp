#include "stdafx.h"

namespace LT
{
    // Создать таблицу лексем заданного размера
    LexTable Create(int size)
    {
        LexTable* tabl = new LexTable;

        // Проверить, не превышено ли максимальное количество лексем в таблице
        if (size > LT_MAXSIZE)
        {
            throw ERROR_THROW(2); // Вызвать ошибку с кодом 2, если превышено максимальное количество лексем (> 4096)
        }

        tabl->maxsize = size; // Установить максимальный размер таблицы
        tabl->size = 0; // Установить текущий размер таблицы
        tabl->table = new Entry[size]; // Создать новую запись в таблице

        return *tabl; // Вернуть созданную таблицу
    }

    // Добавить запись в таблицу лексем
    void Add(LexTable& lextable, Entry entry)
    {
        // Проверить, не превышено ли максимальное количество лексем в таблице
        if (lextable.size + 1 > lextable.maxsize)
        {
            throw ERROR_THROW(114); // Вызвать ошибку с кодом 114, если превышено максимальное количество лексем в таблице
        }

        lextable.table[lextable.size] = entry; // Добавить запись в таблицу
        lextable.size += 1; // Увеличить текущий размер таблицы
    }

    // Очистка записи
    void Clear(Entry& entry) {
        entry.idxTI = -1;
        entry.lexema = NULL;
        entry.sn = -1;
        entry.comm = "";
    }

    // Получить запись из таблицы лексем по индексу
    Entry GetEntry(LexTable& lextable, int n)
    {
        return lextable.table[n]; // Вернуть запись по указанному индексу
    }

    // Удалить таблицу лексем
    void Delete(LexTable& lextable)
    {
        delete[] lextable.table; // Освободить память, занимаемую таблицей
    }
};
