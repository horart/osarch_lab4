/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   IEcoMemoryAllocator1
 * </сводка>
 *
 * <описание>
 *   Данный исходный код описывает реализацию интерфейсов IEcoMemoryAllocator1
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2016 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include "IEcoSystem1.h"
#include "CEcoMemoryManager1Lab.h"
#include <stdalign.h>
#include <stddef.h>
#include <stdint.h>


/*
 *
 * <сводка>
 *   Функция QueryInterface
 * </сводка>
 *
 * <описание>
 *   Функция QueryInterface для интерфейса IEcoMemoryAllocator1
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_QueryInterface(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ const UGUID* riid, /* out */ voidptr_t* ppv) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));

    if (me == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }

    /* Проверка и получение запрошенного интерфейса */
    if ( IsEqualUGUID(riid, &IID_IEcoMemoryManager1) ) {
        *ppv = &pCMe->m_pVTblIMgr;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoMemoryAllocator1) ) {
        *ppv = &pCMe->m_pVTblIMem;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoVirtualMemory1) ) {
        *ppv = &pCMe->m_pVTblIVirtual;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoUnknown) ) {
        *ppv = &pCMe->m_pVTblIMgr;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else {
        *ppv = 0;
        return ERR_ECO_NOINTERFACE;
    }

    return ERR_ECO_SUCCESS;
}

/*
 *
 * <сводка>
 *   Функция AddRef
 * </сводка>
 *
 * <описание>
 *   Функция AddRef для интерфейса IEcoMemoryAllocator1
 * </описание>
 *
 */
uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_AddRef(/* in */ IEcoMemoryAllocator1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));

    if (me == 0 ) {
        return -1;
    }

    return atomicincrement_int32_t(&pCMe->m_cRef);
}

/*
 *
 * <сводка>
 *   Функция Release
 * </сводка>
 *
 * <описание>
 *   Функция Release для интерфейса IEcoMemoryAllocator1
 * </описание>
 *
 */
uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Release(/* in */ IEcoMemoryAllocator1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));

    if (me == 0 ) {
        return -1;
    }

    /* Уменьшение счетчика ссылок на компонент */
    atomicdecrement_int32_t(&pCMe->m_cRef);

    /* В случае обнуления счетчика, освобождение данных экземпляра */
    if ( pCMe->m_cRef == 0 ) {
        deleteCEcoMemoryManager1Lab_623E1838((IEcoMemoryManager1*)pCMe);
        return 0;
    }
    return pCMe->m_cRef;
}

/*
 *
 * <сводка>
 *   Функция Alloc
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Alloc(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ uint32_t size) {
    CEcoMemoryManager1Lab_623E1838 *pCMe =
    (CEcoMemoryManager1Lab_623E1838 *)(
        (char *)me -
        offsetof(CEcoMemoryManager1Lab_623E1838, m_pVTblIMem)
);
    if(size == 0) {
        return 0; // его разыменовывать и так не станут. free будет безопасен
    }
    size = size + (alignof(max_align_t) - (size % alignof(max_align_t))) % alignof(max_align_t);
    uint32_t sizeWithCtlBlock = size + sizeof(CEcoMemoryManager1LabCtlBlock);


    if(!pCMe->m_pFirstInMemoryCtlBlock) {
	if (sizeWithCtlBlock > pCMe->m_iAllocArenaSize) {
	    return 0;
	}
	CEcoMemoryManager1LabCtlBlock* ctlBlock = (CEcoMemoryManager1LabCtlBlock*) pCMe->m_pAllocArenaStart;
	*ctlBlock = (CEcoMemoryManager1LabCtlBlock){
		.prev = 0,
		.next = 0,
		.allocSizeWithThisBlock = sizeWithCtlBlock,
	};
        pCMe->m_pLatestAllocCtlBlock = ctlBlock;
        pCMe->m_pFirstInMemoryCtlBlock = ctlBlock;
	return ctlBlock+1;
    }

    CEcoMemoryManager1LabCtlBlock* curr = pCMe->m_pLatestAllocCtlBlock;
    do {
        char* afterCurr;
        char* nextStart;
	CEcoMemoryManager1LabCtlBlock* designatedNext;
        if (!curr) { // wraparound branch
	    afterCurr = pCMe->m_pAllocArenaStart;
	    nextStart = (char*) pCMe->m_pFirstInMemoryCtlBlock; // this exists for sure as we are not empty
	    designatedNext = pCMe->m_pFirstInMemoryCtlBlock;
	} else {
	    afterCurr = (char*) curr + curr->allocSizeWithThisBlock;
	    nextStart = curr->next ? ((char*) curr->next) : pCMe->m_pAllocArenaStart + pCMe->m_iAllocArenaSize;
	    designatedNext = curr->next;
	}
	uint32_t spaceBetweenCurrAndNext = nextStart - afterCurr;
	if(sizeWithCtlBlock <= spaceBetweenCurrAndNext) { // there IS space
	    CEcoMemoryManager1LabCtlBlock* ctlBlock = (CEcoMemoryManager1LabCtlBlock*) afterCurr;
	    *ctlBlock = (CEcoMemoryManager1LabCtlBlock){
		.prev = curr,
		.next = designatedNext,
		.allocSizeWithThisBlock = sizeWithCtlBlock,
	    };
            pCMe->m_pLatestAllocCtlBlock = ctlBlock;

	    if (designatedNext) {
		designatedNext->prev = ctlBlock;
	    }
	    if (curr) {
		curr->next = ctlBlock;
	    }
	    if (curr == 0) {
	        pCMe->m_pFirstInMemoryCtlBlock = ctlBlock;
	    }
	    return ctlBlock + 1;
	}
        curr = designatedNext;
    } while(curr != pCMe->m_pLatestAllocCtlBlock); // if this is true, we came to where we started, meaning there is no memory
    return 0;
}

/*
 *
 * <сводка>
 *   Функция Free
 * </сводка>
 *
 * <описание>
 *   Безопасно передавать 0
 * </описание>
 *
 */
void ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Free(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv) {
    CEcoMemoryManager1Lab_623E1838 *pCMe =
        (CEcoMemoryManager1Lab_623E1838 *)(
        (char *)me -
        offsetof(CEcoMemoryManager1Lab_623E1838, m_pVTblIMem)
        );
    // считаем что нам передали malloc-нутый адрес или NULL. Иначе поведение не определяем
    if(pv == 0) {
        return;
    }
    CEcoMemoryManager1LabCtlBlock* ctlBlock = pv;
    --ctlBlock;
    
    // let's handle prev stuff
    if(ctlBlock->prev) {
        ctlBlock->prev->next = ctlBlock->next;
    }
    else {
    	pCMe->m_pFirstInMemoryCtlBlock = ctlBlock->next;
    }

    if (pCMe->m_pLatestAllocCtlBlock == ctlBlock) {
        pCMe->m_pLatestAllocCtlBlock = ctlBlock->prev; // this WILL move the latest ptr backward however logically it will lead to less fragmentation and the design is simpler so i decided to keep it. I propose to consider it as an implementation detail
    }
    
    // let's now handle the next stuff
    if(ctlBlock->next) {
        ctlBlock->next->prev = ctlBlock->prev;
    }
}

/*
 *
 * <сводка>
 *   Функция Realloc
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Realloc(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv, /* in */ uint32_t size) {
    if(pv == 0) {
	return me->pVTbl->Alloc(me, size);
    }
    // let's try inplacing first
    CEcoMemoryManager1Lab_623E1838 *pCMe =
        (CEcoMemoryManager1Lab_623E1838 *)(
        (char *)me -
        offsetof(CEcoMemoryManager1Lab_623E1838, m_pVTblIMem)
        );
    CEcoMemoryManager1LabCtlBlock* ctlBlock = pv;
    --ctlBlock;
    uint32_t dataSize = ctlBlock->allocSizeWithThisBlock - sizeof(CEcoMemoryManager1LabCtlBlock);
    if(ctlBlock->allocSizeWithThisBlock - sizeof(CEcoMemoryManager1LabCtlBlock) >= size) {
	// shrinking only in place, obviously it will fit
	ctlBlock->allocSizeWithThisBlock = size + sizeof(CEcoMemoryManager1LabCtlBlock);
	ctlBlock->allocSizeWithThisBlock += (alignof(max_align_t) - size % alignof(max_align_t)) % alignof(max_align_t);
	return pv;
    }
    else {
	// try to expand in place. it might not fit
	char* startOfNext = ctlBlock->next ? (char*) ctlBlock->next : pCMe->m_pAllocArenaStart + pCMe->m_iAllocArenaSize;
	uint32_t newSize = sizeof(CEcoMemoryManager1LabCtlBlock) + size;
	newSize += (alignof(max_align_t) - newSize % alignof(max_align_t)) % alignof(max_align_t);
        if ((char*) ctlBlock + newSize <= startOfNext) {
	    ctlBlock->allocSizeWithThisBlock = newSize;
	    return pv;
	}
    }

    char* ret = me->pVTbl->Alloc(me, size);
    if (ret && pv) {
        for(uint32_t i = 0; i < dataSize; ++i) {
	    ret[i] = ((char*)pv)[i];
	}
	me->pVTbl->Free(me, pv);
    }
    return ret;
}

/*
 *
 * <сводка>
 *   Функция Copy
 * </сводка>
 *
 * <описание>
 * Может изменить src при перекрывающихся областях
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Copy(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pvDst, /* in */ voidptr_t pvSrc, /* in */ uint32_t size) {
    char *src = pvSrc, *dst = pvDst;
    while(size--) *dst++ = *src++;
    return pvDst;
}

/*
 *
 * <сводка>
 *   Функция Fill
 * </сводка>
 *
 * <описание>
 *   весь переданный диапозон должен быть безопасно разыменуемым. Возвращает pvDst
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Fill(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pvDst, /* in */ char_t Fill, /* in */ uint32_t size) {
    char *dst = pvDst;
    while(size--) *dst++ = Fill;
    return pvDst;
}

/*
 *
 * <сводка>
 *   Функция Compare
 * </сводка>
 *
 * <описание>
 *   Лексикографическое сравнение строк равной длины. -1/0/+1
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Compare(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv1, /* in */ voidptr_t pv2, /* in */ uint32_t size) {
    char *a = pv1, *b = pv2; 
    for (uint32_t i = 0; i < size; ++i) {
        if (a[i] < b[i]) return -1;
        if (a[i] > b[i]) return 1;
    }
    return 0;
}
