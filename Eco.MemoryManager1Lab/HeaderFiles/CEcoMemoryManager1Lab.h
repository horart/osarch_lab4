/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   CEcoMemoryManager1Lab
 * </сводка>
 *
 * <описание>
 *   Данный заголовок описывает реализацию компонента CEcoMemoryManager1Lab
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#ifndef __C_ECO_MEMORY_MANAGER_1_LAB_H__
#define __C_ECO_MEMORY_MANAGER_1_LAB_H__

#include "IEcoMemoryManager1.h"
#include "IEcoSystem1.h"
#include "IEcoVirtualMemory1.h"
#include <stddef.h>
#include <stdalign.h>

#ifdef ECO_BCM283X
#include "IdEcoIPCCMailbox1.h"
#include "DefEcoIPCCMailbox1BCM283x.h"
#endif



/*
 * Пустые указатели на соседние блоки значат, что таких блоков еще нет.
 * allocSize включает в себя паддинг и может быть больше, чем запрошенный вызывающим размер на его размер.
 * Будем выравнивать все контрольные блоки и блоки данных до max_align_t для простоты.
 * Начало и конец арены выравнены.
 */
typedef struct CEcoMemoryManager1LabCtlBlock {
    alignas(max_align_t) struct CEcoMemoryManager1LabCtlBlock* prev;
    struct CEcoMemoryManager1LabCtlBlock* next;
    uint32_t allocSizeWithThisBlock;

} CEcoMemoryManager1LabCtlBlock;

typedef struct CEcoMemoryManager1Lab_623E1838 {

    /* Таблица функций интерфейса IEcoMemoryManager1 */
    IEcoMemoryManager1VTbl* m_pVTblIMgr;

    /* Таблица функций интерфейса IEcoMemoryAllocator1 */
    IEcoMemoryAllocator1VTbl* m_pVTblIMem;

    /* Таблица функций интерфейса IEcoVirtualMemory1 */
    IEcoVirtualMemory1VTbl* m_pVTblIVirtual;

    /* Счетчик ссылок */
    uint32_t m_cRef;

    /* Обработчик страничного нарушения PageFault */
    void (*DataAbortHandler)(void);

    /* Интерфейс для работы с зарезервированной памятью */
    IEcoMemoryAllocator1* m_pIBusMem;

    /* Системный интерфейс */
    IEcoSystem1* m_pISys;

#ifdef ECO_BCM283X
    IEcoIPCCMailbox1* m_pIProperty;
#endif

    /* Данные экземпляра */
    uint32_t m_iAllocArenaSize;
    char_t* m_pAllocArenaStart;
    CEcoMemoryManager1LabCtlBlock* m_pLatestAllocCtlBlock;
    CEcoMemoryManager1LabCtlBlock* m_pFirstInMemoryCtlBlock;

} CEcoMemoryManager1Lab_623E1838, *CEcoMemoryManager1Lab_623E1838Ptr;

/* Инициализация экземпляра */
int16_t ECOCALLMETHOD initCEcoMemoryManager1Lab_623E1838(/*in*/ IEcoMemoryManager1Ptr_t me, /* in */ IEcoUnknown *pIUnkSystem);
/* Создание экземпляра */
int16_t ECOCALLMETHOD createCEcoMemoryManager1Lab_623E1838(/* in */ IEcoUnknown* pIUnkSystem, /* in */ IEcoUnknown* pIUnkOuter, /* out */ IEcoMemoryManager1Ptr_t* ppIMemMgr);
/* Удаление */
void ECOCALLMETHOD deleteCEcoMemoryManager1Lab_623E1838(/* in */ IEcoMemoryManager1Ptr_t pIMemMgr);

#endif /* __C_ECO_MEMORY_MANAGER_1_LAB_H__ */
