/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   EcoVFB1
 * </сводка>
 *
 * <описание>
 *   Данный исходный файл является точкой входа
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */


/* Eco OS */
#include "IEcoSystem1.h"
#include "IdEcoMemoryManager1.h"
#include "IdEcoMemoryManager1Lab.h"
#include "IEcoVirtualMemory1.h"
#include "IEcoTaskScheduler1.h"
#include "IdEcoTaskScheduler1Lab.h"
#include "IdEcoTimer1.h"
#include "IEcoSystemTimer1.h"
#include "IdEcoInterfaceBus1.h"
#include "IdEcoFileSystemManagement1.h"
#include "IEcoInterfaceBus1MemExt.h"
#include "IdEcoIPCCMailbox1.h"
#include "IdEcoVFB1.h"
#include "IEcoVBIOS1Video.h"
#include "IdEcoMutex1Lab.h"
#include "IdEcoSemaphore1Lab.h"
#include "DefEcoIPCCMailbox1BCM283x.h"
#include <stddef.h>
#include <stdalign.h>
#include <stdint.h>

/* Начало свободного участка памяти */
extern char_t __heap_start__;

/* Указатель на интерфейс для работы c мьютекс */
IEcoMutex1* g_pIMutex = 0;
/* Указатель на интерфейс для работы c семафор */
IEcoSemaphore1* g_pISemaphore = 0;

/* Указатель на интерфейсы */
IEcoVBIOS1Video* g_pIVideo = 0;
IEcoSystemTimer1* g_pISysTimer = 0;
IEcoIPCCMailbox1* g_pIMailbox = 0;

char_t g_strTask[2] = {0};


void TimerHandler(void) {
    g_pIMutex->pVTbl->Lock(g_pIMutex);
    //g_pISemaphore->pVTbl->Wait(g_pISemaphore, 0);
    if (g_strTask[0] == '\\') {
        g_strTask[0] = '|';
    }
    else if (g_strTask[0] == '|') {
        g_strTask[0] = '/';
    }
    else if (g_strTask[0] == '/') {
        g_strTask[0] = '-';
    }
    else  {
        g_strTask[0] = '\\';
    }
    g_pIMutex->pVTbl->UnLock(g_pIMutex);
    //g_pISemaphore->pVTbl->Post(g_pISemaphore);
}

void printProgress() {
    if (g_strTask[0] == '\\') {
        g_strTask[0] = '|';
    }
    else if (g_strTask[0] == '|') {
        g_strTask[0] = '/';
    }
    else if (g_strTask[0] == '/') {
        g_strTask[0] = '-';
    }
    else  {
        g_strTask[0] = '\\';
    }
    g_pIVideo->pVTbl->WriteString(g_pIVideo, 0, 0, 1, 0, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, g_strTask, 1);
}

void Task1() {
    uint64_t currentTime = g_pISysTimer->pVTbl->get_SingleTimerCounter(g_pISysTimer);
    uint64_t endTime = currentTime +  5000000ul;
    uint64_t changeTime = currentTime;
    g_pIVideo->pVTbl->WriteString(g_pIVideo, 0, 0, 0, 0, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, "1", 1);
    while ( endTime >= currentTime) {
        if (changeTime >= currentTime) {
            printProgress();
            changeTime += 50000ul;
        }
        currentTime = g_pISysTimer->pVTbl->get_SingleTimerCounter(g_pISysTimer);
    }
}

void Task2() {
    uint64_t currentTime = g_pISysTimer->pVTbl->get_SingleTimerCounter(g_pISysTimer);
    uint64_t endTime = currentTime +  5000000ul;
    uint64_t changeTime = currentTime;
    g_pIVideo->pVTbl->WriteString(g_pIVideo, 0, 0, 0, 0, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, "2", 1);
    while ( endTime >= currentTime) {
        if (changeTime >= currentTime) {
            printProgress();
            changeTime += 50000ul;
        }
        currentTime = g_pISysTimer->pVTbl->get_SingleTimerCounter(g_pISysTimer);
    }
}

void Task3() {
    uint64_t currentTime = g_pISysTimer->pVTbl->get_SingleTimerCounter(g_pISysTimer);
    uint64_t endTime = currentTime +  5000000ul;
    uint64_t changeTime = currentTime;
    g_pIVideo->pVTbl->WriteString(g_pIVideo, 0, 0, 0, 0, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, "3", 1);
    while ( endTime >= currentTime) {
        if (changeTime >= currentTime) {
            printProgress();
            changeTime += 50000ul;
        }
        currentTime = g_pISysTimer->pVTbl->get_SingleTimerCounter(g_pISysTimer);
    }
}

/*
 *
 * <сводка>
 *   Функция SetScreenResolution
 * </сводка>
 *
 * <описание>
 *   Функция изменяет разрешение экрана через интерфейс почтового ящика
 *   прошивки (IEcoIPCCMailbox1).
 * </описание>
 *
 */
void SetScreenResolution(uint32_t width, uint32_t height) {
    uint32_t buffer[5] = { 0 };
    if (g_pIMailbox == 0) {
        return;
    }
    /* Установка физического разрешения экрана */
    g_pIMailbox->pVTbl->ProcessingByArgs(g_pIMailbox, ECO_MB_CHANNEL_PROPERTY_ARM, &buffer[0], 5, ECO_MB_CHANNEL_PROPERTY_SET_PHYSICAL_WIDTH_HEIGHT, 8, 8, width, height);
    /* Установка виртуального разрешения экрана */
    g_pIMailbox->pVTbl->ProcessingByArgs(g_pIMailbox, ECO_MB_CHANNEL_PROPERTY_ARM, &buffer[0], 5, ECO_MB_CHANNEL_PROPERTY_SET_VIRTUAL_WIDTH_HEIGHT, 8, 8, width, height);
}

static alignas(max_align_t) unsigned char g_nextFitArena[256];

static void RunNextFitTests(IEcoInterfaceBus1* pIBus, IEcoVBIOS1Video* pIVideo) {
    IEcoMemoryManager1* pLabMgr = 0;
    IEcoMemoryAllocator1* pLabAlloc = 0;
    void* a = 0;
    void* b = 0;
    void* c = 0;
    void* d = 0;
    void* e = 0;
    void* f = 0;
    void* g = 0;
    uint8_t passed[6] = {0};
    int16_t result;

    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1Lab, 0,
                                         &IID_IEcoMemoryManager1, (void**)&pLabMgr);
    if (result != 0 || pLabMgr == 0) {
        goto ShowResults;
    }
    result = pLabMgr->pVTbl->Init(pLabMgr, g_nextFitArena, sizeof(g_nextFitArena));
    if (result != 0) {
        goto ShowResults;
    }
    result = pLabMgr->pVTbl->QueryInterface(pLabMgr, &IID_IEcoMemoryAllocator1,
                                            (void**)&pLabAlloc);
    if (result != 0 || pLabAlloc == 0) {
        goto ShowResults;
    }

    a = pLabAlloc->pVTbl->Alloc(pLabAlloc, 16);
    b = pLabAlloc->pVTbl->Alloc(pLabAlloc, 16);
    c = pLabAlloc->pVTbl->Alloc(pLabAlloc, 16);
    if (a == 0 || b == 0 || c == 0 ||
        (uintptr_t)a % alignof(max_align_t) != 0 ||
        (uintptr_t)b % alignof(max_align_t) != 0 ||
        (uintptr_t)c % alignof(max_align_t) != 0 ||
        !((uintptr_t)a < (uintptr_t)b && (uintptr_t)b < (uintptr_t)c)) {
        goto ShowResults;
    }
    passed[0] = 1;
    ((unsigned char*)a)[0] = 0xA1;
    ((unsigned char*)c)[0] = 0xC3;

    pLabAlloc->pVTbl->Free(pLabAlloc, b);
    d = pLabAlloc->pVTbl->Alloc(pLabAlloc, 16);
    if (d == 0 || d == b || (uintptr_t)d <= (uintptr_t)c) {
        goto ShowResults;
    }
    passed[1] = 1;

    e = pLabAlloc->pVTbl->Alloc(pLabAlloc, 32);
    f = pLabAlloc->pVTbl->Alloc(pLabAlloc, 16);
    if (e == 0 || f != b) {
        goto ShowResults;
    }
    passed[2] = 1;

    if (pLabAlloc->pVTbl->Alloc(pLabAlloc, 257) != 0 ||
        ((unsigned char*)a)[0] != 0xA1 || ((unsigned char*)c)[0] != 0xC3) {
        goto ShowResults;
    }
    passed[3] = 1;

    pLabAlloc->pVTbl->Free(pLabAlloc, a);
    pLabAlloc->pVTbl->Free(pLabAlloc, c);
    pLabAlloc->pVTbl->Free(pLabAlloc, d);
    pLabAlloc->pVTbl->Free(pLabAlloc, e);
    pLabAlloc->pVTbl->Free(pLabAlloc, f);
    g = pLabAlloc->pVTbl->Alloc(pLabAlloc, 16);
    passed[4] = g == a;
    if (g != 0) {
        pLabAlloc->pVTbl->Free(pLabAlloc, g);
    }
    if (!passed[4]) {
        goto ShowResults;
    }

    result = pLabMgr->pVTbl->Init(pLabMgr, g_nextFitArena, sizeof(g_nextFitArena));
    if (result != 0) {
        goto ShowResults;
    }
    a = pLabAlloc->pVTbl->Alloc(pLabAlloc, 16);
    b = pLabAlloc->pVTbl->Alloc(pLabAlloc, 16);
    c = pLabAlloc->pVTbl->Alloc(pLabAlloc, 16);
    e = pLabAlloc->pVTbl->Alloc(pLabAlloc, 80);
    if (a == 0 || b == 0 || c == 0 || e == 0) {
        goto ShowResults;
    }
    pLabAlloc->pVTbl->Free(pLabAlloc, a);
    d = pLabAlloc->pVTbl->Alloc(pLabAlloc, 16);
    if (d != a) {
        goto ShowResults;
    }
    pLabAlloc->pVTbl->Free(pLabAlloc, d);
    f = pLabAlloc->pVTbl->Alloc(pLabAlloc, 16);
    passed[5] = f == a;

ShowResults:
    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 2, 7,
        passed[0] ? CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN : CHARACTER_ATTRIBUTE_FORE_COLOR_YELLOW,
        passed[0] ? "Alloc/alignment: PASS" : "Alloc/alignment: FAIL", 21);
    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 2, 8,
        passed[1] ? CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN : CHARACTER_ATTRIBUTE_FORE_COLOR_YELLOW,
        passed[1] ? "Next Fit: PASS" : "Next Fit: FAIL", 14);
    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 2, 9,
        passed[2] ? CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN : CHARACTER_ATTRIBUTE_FORE_COLOR_YELLOW,
        passed[2] ? "Wrap/reuse: PASS" : "Wrap/reuse: FAIL", 16);
    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 2, 10,
        passed[3] ? CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN : CHARACTER_ATTRIBUTE_FORE_COLOR_YELLOW,
        passed[3] ? "No space/data: PASS" : "No space/data: FAIL", 19);
    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 2, 11,
        passed[4] ? CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN : CHARACTER_ATTRIBUTE_FORE_COLOR_YELLOW,
        passed[4] ? "Free all/reuse: PASS" : "Free all/reuse: FAIL", 20);
    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 2, 12,
        passed[5] ? CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN : CHARACTER_ATTRIBUTE_FORE_COLOR_YELLOW,
        passed[5] ? "Free cursor: PASS" : "Free cursor: FAIL", 17);

    if (pLabAlloc != 0) {
        pLabAlloc->pVTbl->Release(pLabAlloc);
    }
    if (pLabMgr != 0) {
        pLabMgr->pVTbl->Release(pLabMgr);
    }
}

/*
 *
 * <сводка>
 *   Функция EcoMain
 * </сводка>
 *
 * <описание>
 *   Функция EcoMain - точка входа
 * </описание>
 *
 */
int16_t EcoMain(IEcoUnknown* pIUnk) {
    int16_t result = -1;
    /* Указатель на системный интерфейс */
    IEcoSystem1* pISys = 0;
    /* Указатель на интерфейс работы с системной интерфейсной шиной */
    IEcoInterfaceBus1* pIBus = 0;
    /* Указатель на интерфейс работы с памятью */
    IEcoMemoryAllocator1* pIMem = 0;
    IEcoMemoryManager1* pIMemMgr = 0;
    IEcoInterfaceBus1MemExt* pIMemExt = 0;
    IEcoVirtualMemory1* pIVrtMem = 0;
    /* Указатель на интерфейс для работы с планировщиком */
    IEcoTaskScheduler1* pIScheduler = 0;
    IEcoTask1* pITask1 = 0;
    IEcoTask1* pITask2 = 0;
    IEcoTask1* pITask3 = 0;
    /* Указатель на интерфейс для работы c буфером кадров видеоустройства */
    IEcoVFB1* pIVFB = 0;
    ECO_VFB_1_SCREEN_MODE xScreenMode = {0};
    IEcoVBIOS1Video* pIVideo = 0;
    /* Указатель на интерфейс для работы c системным таймером */
    IEcoSystemTimer1* pISysTimer = 0;
    /* Указатель на интерфейс для работы c таймером */
    IEcoTimer1* pITimer = 0;

    char_t* strHello = "Hello, World!";
    uint16_t offset = 0;
    uint16_t x1 = 0;
    uint16_t y1 = 32;
    uint16_t x2 = 70;
    byte_t color = 170; /* 3-3-2 bit RGB */

    /* Создание экземпляра интерфейсной шины */
    result = GetIEcoComponentFactoryPtr_00000000000000000000000042757331->pVTbl->Alloc(GetIEcoComponentFactoryPtr_00000000000000000000000042757331, 0, 0, &IID_IEcoInterfaceBus1, (void **)&pIBus);
    /* Проверка */
    if (result != 0 && pIBus == 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Регистрация статического компонента для работы с памятью */
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoMemoryManager1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_0000000000000000000000004D656D31);
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoMemoryManager1Lab, (IEcoUnknown*)GetIEcoComponentFactoryPtr_81589BFED0B84B1194524BEE623E1838);
    /* Проверка */
    if (result != 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Регистрация статического компонента для работы с ящиком прошивки */
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoIPCCMailbox1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_F10BC39A4F2143CF8A1E104650A2C302);
    /* Проверка */
    if (result != 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Запрос расширения интерфейсной шины */
    result = pIBus->pVTbl->QueryInterface(pIBus, &IID_IEcoInterfaceBus1MemExt, (void**)&pIMemExt);
    if (result == 0 && pIMemExt != 0) {
        /* Установка расширения менаджера памяти */
        pIMemExt->pVTbl->set_Manager(pIMemExt, &CID_EcoMemoryManager1);
        //pIMemExt->pVTbl->set_Manager(pIMemExt, &CID_EcoMemoryManager1Lab);
        /* Установка разрешения расширения пула */
        pIMemExt->pVTbl->set_ExpandPool(pIMemExt, 1);
    }

    /* Получение интерфейса управления памятью */
    pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1, 0, &IID_IEcoMemoryManager1, (void**) &pIMemMgr);
    //pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1Lab, 0, &IID_IEcoMemoryManager1, (void**) &pIMemMgr);
    if (result != 0 || pIMemMgr == 0) {
        /* Возврат в случае ошибки */
        return result;
    }

    /* Выделение области памяти 512 КБ */
    pIMemMgr->pVTbl->Init(pIMemMgr, &__heap_start__, 0x080000);

    /* Получение интерфейса для работы с виртуальной памятью */
    result = pIMemMgr->pVTbl->QueryInterface(pIMemMgr, &IID_IEcoVirtualMemory1, (void**)&pIVrtMem);
    if (result == 0 && pIVrtMem != 0) {
        /* Инициализация виртуальной памяти */
        result = pIVrtMem->pVTbl->Init(pIVrtMem);
        /* TO DO */
    }
    /* Регистрация статического компонента для работы с планировщиком */
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoTaskScheduler1Lab, (IEcoUnknown*)GetIEcoComponentFactoryPtr_902ABA722D34417BB714322CC761620F);
    /* Проверка */
    if (result != 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Регистрация статического компонента для работы с таймером */
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoTimer1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_8DB93F3DF5B947D4A67F7C100B569723);
    /* Проверка */
    if (result != 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Регистрация статического компонента для работы с VBF */
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoVFB1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_939B1DCDB6404F7D9C072291AF252188);
    /* Проверка */
    if (result != 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Регистрация статического компонента для работы с мьютекс */
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoMutex1Lab, (IEcoUnknown*)GetIEcoComponentFactoryPtr_2F48BBCBE4884CC08ECFC45990017215);
    /* Проверка */
    if (result != 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Регистрация статического компонента для работы с семафор */
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoSemaphore1Lab, (IEcoUnknown*)GetIEcoComponentFactoryPtr_0741985B8FD0476C867CAE177CD26E7C);
    /* Проверка */
    if (result != 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Получение интерфейса для работы с планировщиком */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoTaskScheduler1Lab, 0, &IID_IEcoTaskScheduler1, (void**) &pIScheduler);
    /* Проверка */
    if (result != 0 || pIScheduler == 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Инициализация */
    pIScheduler->pVTbl->InitWith(pIScheduler, pIBus, &__heap_start__+0x090000, 0x080000);

    /* Создание статических задач */
    pIScheduler->pVTbl->NewTask(pIScheduler, Task1, 0, 0x100, &pITask1);
    pIScheduler->pVTbl->NewTask(pIScheduler, Task2, 0, 0x100, &pITask2);
    pIScheduler->pVTbl->NewTask(pIScheduler, Task3, 0, 0x100, &pITask3);

    /* Получение интерфейса для работы с мьютекс */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMutex1Lab, 0, &IID_IEcoMutex1, (void**) &g_pIMutex);
    /* Проверка */
    if (result != 0 || g_pIMutex == 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Получение интерфейса для работы с семафор */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoSemaphore1Lab, 0, &IID_IEcoSemaphore1, (void**) &g_pISemaphore);
    /* Проверка */
    if (result != 0 || g_pISemaphore == 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Получение интерфейса для работы с системным таймером */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoTimer1, 0, &IID_IEcoSystemTimer1, (void**) &pISysTimer);
    /* Проверка */
    if (result != 0 || pISysTimer == 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }
    g_pISysTimer = pISysTimer;

    /* Получение интерфейса для работы с почтовым ящиком прошивки */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoIPCCMailbox1, 0, &IID_IEcoIPCCMailbox1, (void**) &g_pIMailbox);
    /* Проверка */
    if (result != 0 || g_pIMailbox == 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Установка обработчика прерывания программируемого таймера */
    result = pISysTimer->pVTbl->QueryInterface(pISysTimer, &IID_IEcoTimer1, (void**)&pITimer);
    /* Проверка */
    if (result != 0 || pITimer == 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    pITimer->pVTbl->set_Interval(pITimer, 100000);
    pITimer->pVTbl->set_IrqHandler(pITimer, TimerHandler);
    pITimer->pVTbl->Start(pITimer);

    /* Получение интерфейса для работы с видео сервисами VBF */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoVFB1, 0, &IID_IEcoVFB1, (void**) &pIVFB);
    /* Проверка */
    if (result != 0 || pIVFB == 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Получение информации о текущем режиме экрана */
    /* Смена разрешения экрана на 1280x720 через почтовый ящик */
    SetScreenResolution(1280, 720);
    result = pIVFB->pVTbl->get_Mode(pIVFB, &xScreenMode);
    pIVFB->pVTbl->Create(pIVFB, 0, 0, xScreenMode.Width, xScreenMode.Height);
    result = pIVFB->pVTbl->QueryInterface(pIVFB, &IID_IEcoVBIOS1Video, (void**) &pIVideo);

    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 4, 5, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, strHello, 13);

    /* Вывод 1 строки "Эко ОС!!!" - кодовая страница 1251 */
    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, 1, CHARACTER_ATTRIBUTE_FORE_COLOR_YELLOW, "\xdd\xea\xee\x20\xce\xd1\x21\x21\x21", 9);

    /* Рисуем линию - подчеркивание */
    for (offset = x1; offset <= x2; offset++) {
        pIVideo->pVTbl->WriteDot(pIVideo, color, 0, offset, y1);
    }

    /* Вывод 4 строки "Привет Мир!" */
    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 4, 4, CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN, "\xcf\xf0\xe8\xe2\xe5\xf2\x20\xcc\xe8\xf0\x21", 11);
    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 4, 5, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, strHello, 13);

    /* Возврат разрешения экрана на 640x480 через почтовый ящик */
    SetScreenResolution(640, 480);
    result = pIVFB->pVTbl->get_Mode(pIVFB, &xScreenMode);
    pIVFB->pVTbl->Create(pIVFB, 0, 0, xScreenMode.Width, xScreenMode.Height);

    RunNextFitTests(pIBus, pIVideo);

    g_pIVideo = pIVideo;
    pIScheduler->pVTbl->Start(pIScheduler);

    while(1) {
        asm volatile ("NOP\n\t" ::: "memory");
    }

Release:

    /* Освобождение интерфейса для работы с почтовым ящиком прошивки */
    if (g_pIMailbox != 0) {
        g_pIMailbox->pVTbl->Release(g_pIMailbox);
    }

    /* Освобождение интерфейса для работы с интерфейсной шиной */
    if (pIBus != 0) {
        pIBus->pVTbl->Release(pIBus);
    }

    /* Освобождение интерфейса работы с памятью */
    if (pIMem != 0) {
        pIMem->pVTbl->Release(pIMem);
    }

    /* Освобождение интерфейса VFB */
    if (pIVFB != 0) {
        pIVFB->pVTbl->Release(pIVFB);
    }

    /* Освобождение системного интерфейса */
    if (pISys != 0) {
        pISys->pVTbl->Release(pISys);
    }

    return result;
}

