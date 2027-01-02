/** ****************************************************************************
 *
 * \file	lwl_mdlList.h
 *
 * \brief	Header file for the multiple doubly linked lists implementation.
 *
 ******************************************************************************/
/*
 *  2026-04-29
 *
 *  Copyright (c) Ari Suomi
 *
 *------------------------------------------------------------------------------
 *
 *  Redistribution and use in source and binary forms, with or without
 *  modification, are permitted provided that the following conditions are met:
 *
 *  1. Redistributions of source code must retain the above copyright notice,
 *     this list of conditions and the following disclaimer.
 *
 *  2. Redistributions in binary form must reproduce the above copyright notice,
 *     this list of conditions and the following disclaimer in the documentation
 *     and/or other materials provided with the distribution.
 *
 *  3. Neither the name of the copyright holder nor the names of its
 *     contributors may be used to endorse or promote products derived from
 *     this software without specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 *  AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 *  IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 *  ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 *  LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 *  CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 *  SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 *  INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 *  CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 *  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 *  POSSIBILITY OF SUCH DAMAGE.
 *
 ******************************************************************************/

#ifndef LWL_MDLLIST_H_INCLUDED
#define LWL_MDLLIST_H_INCLUDED

/*******************************************************************************
;
;	I N C L U D E S
;
;-----------------------------------------------------------------------------*/

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#include "lwl_port.h"
#include "lwl/lwl_dlList.h"
#include "lwl/lwl_mdlListTypes.h"

/*******************************************************************************
;
;	D E F I N E S
;
;-----------------------------------------------------------------------------*/

/**
 * Maximum number of lists. Each list has one bit in the 16-bit list map.
 */
#define LWL__MDLLIST_MAX_LISTS 16U

/*******************************************************************************
;
;	T Y P E S
;
;-----------------------------------------------------------------------------*/

/*******************************************************************************
;
;	D A T A
;
;-----------------------------------------------------------------------------*/

/*******************************************************************************
;
;	F U N C T I O N S
;
;-----------------------------------------------------------------------------*/

/** ****************************************************************************
 *
 * \brief		Initialize list node.
 *
 * \param[out]	pNode	Pointer to the node.
 *
 ******************************************************************************/
inline void lwl_mdlListNodeInit(
	lwl_MdlListNode * pNode
) {
	lwl__portAssert(pNode != NULL);

	lwl_dlListNodeInit(&pNode->dlListNode);
}

/** ****************************************************************************
 *
 * \brief		Initialize list.
 *
 * \param[out]	pMdlList	Pointer to the list.
 * \param[out]	pDlLists	Pointer to array of lists.
 * \param		listCount	Number of lists in the array. Must be a value from
 * 							1 to 16.
 *
 ******************************************************************************/
inline void lwl_mdlListInit(
	lwl_MdlList * pMdlList,
	lwl_DlList *  pDlLists,
	uint8_t		  listCount
) {
	lwl__portAssert(pMdlList != NULL);
	lwl__portAssert(pDlLists != NULL);

	if ((listCount > 0U) && (listCount <= LWL__MDLLIST_MAX_LISTS)) {
		for (uint8_t listIdx = 0U; listIdx < listCount; listIdx++) {
			lwl_dlListInit(&pDlLists[listIdx]);
		}

	} else {
		lwl__portAssert(false);
	}

	pMdlList->pLists = pDlLists;
	pMdlList->listMap = 0U;
}

/** ****************************************************************************
 *
 * \brief		Insert the supplied node to the list.
 *
 * \param		pMdlList	Pointer to list.
 * \param		pNew		Pointer to node that should be inserted.
 * \param		listIdx		The list index. This determines which list should be
 * 							used. Higher numbers will be popped first. The value
 * 							may not be equal or exceed the listCount supplied to
 * 							lwl_mdlListInit().
 *
 * \retval		true		The node was inserted successfully.
 * \retval		false		The node could not be inserted.
 *
 ******************************************************************************/
inline bool lwl_mdlListInsert(
	lwl_MdlList *	  pMdlList,
	lwl_MdlListNode * pNew,
	uint8_t			  listIdx
) {
	lwl__portAssert(pMdlList != NULL);
	lwl__portAssert(pNew != NULL);

	bool wasInserted = false;

	if (listIdx < LWL__MDLLIST_MAX_LISTS) {
		wasInserted = lwl_dlListPushLast(
			&pMdlList->pLists[listIdx],
			&pNew->dlListNode
		);

		if (wasInserted) {
			pMdlList->listMap |= (uint16_t)((uint16_t)1U << listIdx);
		}

	} else {
		lwl__portAssert(false);
	}

	return wasInserted;
}

/** ****************************************************************************
 *
 * \brief		Insert a node that is known to not be in any list.
 *
 * \param		pMdlList	Pointer to list.
 * \param[out]	pNew		Pointer to node that should be inserted. It does not
 * 							have to be initialized.
 * \param		listIdx		The list index. See lwl_mdlListInsert().
 *
 * \details		This is a lighter operation than lwl_mdlListNodeInit() followed
 * 				by lwl_mdlListInsert(), because it does not check if the node is
 * 				already in a list. The list index is only checked with an
 * 				assert.
 *
 * \note		The lists are corrupted if the node already is in a list.
 *
 ******************************************************************************/
inline void lwl_mdlListInsertNew(
	lwl_MdlList *	  pMdlList,
	lwl_MdlListNode * pNew,
	uint8_t			  listIdx
) {
	lwl__portAssert(pMdlList != NULL);
	lwl__portAssert(pNew != NULL);
	lwl__portAssert(listIdx < LWL__MDLLIST_MAX_LISTS);

	lwl_dlListInsertBefore(
		&pMdlList->pLists[listIdx].sentinel,
		&pNew->dlListNode
	);

	pMdlList->listMap |= (uint16_t)((uint16_t)1U << listIdx);
}

/** ****************************************************************************
 *
 * \brief		Quickly store a node pointer to the list.
 *
 * \param		pMdlList	Pointer to list.
 * \param		pNode		Pointer to node that should be stored.
 *
 * \details		This function can be used to store one node pointer to the list
 * 				instead of using it as a list. The stored pointer can be read
 * 				with lwl_mdlListGetStoredPtr(). It is a much lighter operation
 * 				than lwl_mdlListInsert().
 *
 * \note		The list must be empty before storing a node pointer with this
 * 				function. A NULL pointer must be stored back before anything is
 * 				inserted into the list.
 *
 ******************************************************************************/
inline void lwl_mdlListStorePtr(
	lwl_MdlList *	  pMdlList,
	lwl_MdlListNode * pNode
) {
	lwl__portAssert(pMdlList->listMap == 0U);

	lwl_DlListNode * pDlNode = (pNode == NULL)
		? &pMdlList->pLists[0].sentinel
		: &pNode->dlListNode;

	lwl_dlListStorePtr(&pMdlList->pLists[0], pDlNode);
}

/** ****************************************************************************
 *
 * \brief		Get the pointer stored with lwl_mdlListStorePtr().
 *
 * \param[in]	pMdlList	Pointer to list.
 *
 * \return		The pointer that has been stored with lwl_mdlListStorePtr().
 *
 ******************************************************************************/
inline lwl_MdlListNode * lwl_mdlListGetStoredPtr(
	const lwl_MdlList * pMdlList
) {
	lwl__portAssert(pMdlList->listMap == 0U);

	return (lwl_MdlListNode *)lwl_dlListPeekLast(&pMdlList->pLists[0]);
}

/** ****************************************************************************
 *
 * \brief		Remove a node from the list.
 *
 * \param		pMdlList	Pointer to a list.
 * \param		pNode		Pointer to node that should be removed.
 *
 * \retval		true		The node was removed successfully.
 * \retval		false		The node could not be removed.
 *
 ******************************************************************************/
inline bool lwl_mdlListRemove(
	lwl_MdlList *	  pMdlList,
	lwl_MdlListNode * pNode
) {
	lwl__portAssert(pMdlList != NULL);
	lwl__portAssert(pNode != NULL);

	// Get the neighbors before the node is unlinked.
	lwl_DlListNode * pPrev = lwl_dlListGetPrevLink(&pNode->dlListNode);

	const lwl_DlListNode * pNext = lwl_dlListGetNextLink(&pNode->dlListNode);

	bool wasRemoved = lwl_dlListRemove(&pNode->dlListNode);

	/*
	 * The neighbors are the same node only if both are the sentinel, so the
	 * node was the last one in its list. (Both are NULL if the node was not in
	 * a list, so check wasRemoved first.)
	 */
	if (wasRemoved && (pPrev == pNext)) {
		/*
		 * The sentinel is the first member of the list, so its address gives
		 * the list index. Clear the bit in the list map.
		 */
		ptrdiff_t listIdx = (lwl_DlList *)pPrev - pMdlList->pLists;
		lwl__portAssert(
			(listIdx >= 0) &&
			(listIdx < (ptrdiff_t)LWL__MDLLIST_MAX_LISTS)
		);

		pMdlList->listMap &= (uint16_t)(~(1U << (unsigned int)listIdx));
	}

	return wasRemoved;
}

/** ****************************************************************************
 *
 * \brief		Check if any list starting from the supplied index has nodes.
 *
 * \param[in]	pMdlList	Pointer to a list.
 * \param		minListIdx	The lowest list index to check. Must be a value from
 * 							0 to 15.
 *
 * \retval		true		There is a node in the list with the supplied index
 * 							or in a list with a higher index.
 * \retval		false		There are no nodes in these lists.
 *
 ******************************************************************************/
static inline bool lwl_mdlListHasNodes(
	const lwl_MdlList * pMdlList,
	uint8_t				minListIdx
) {
	lwl__portAssert(pMdlList != NULL);
	lwl__portAssert(minListIdx < LWL__MDLLIST_MAX_LISTS);

	return (pMdlList->listMap >> minListIdx) != 0U;
}

/** ****************************************************************************
 *
 * \brief		Peek at the first node.
 *
 * \param[in]	pMdlList	Pointer to a list.
 *
 * \return		Pointer to the first node. Returns NULL if the list is empty.
 *
 ******************************************************************************/
static inline lwl_MdlListNode * lwl_mdlListPeekFirst(
	const lwl_MdlList * pMdlList
) {
	lwl__portAssert(pMdlList != NULL);

	lwl_MdlListNode * pFirst = NULL;

	uint16_t listMap = pMdlList->listMap;
	if (listMap != 0U) {
		const size_t maxIdx = LWL__MDLLIST_MAX_LISTS - 1U;

		uint_fast8_t listIdx = (uint_fast8_t)(maxIdx - lwl__portClz16(listMap));

		pFirst = (lwl_MdlListNode *)lwl_dlListPeekFirst(
			&pMdlList->pLists[listIdx]
		);
	}

	return pFirst;
}

/** ****************************************************************************
 *
 * \brief		Pop the first node.
 *
 * \param		pMdlList	Pointer to a list.
 *
 * \return		Pointer to the popped node. NULL if the list was empty.
 *
 ******************************************************************************/
static inline lwl_MdlListNode * lwl_mdlListPopFirst(
	lwl_MdlList * pMdlList
) {
	lwl__portAssert(pMdlList != NULL);

	lwl_MdlListNode * pNode = NULL;

	uint16_t listMap = pMdlList->listMap;
	if (listMap != 0U) {
		const size_t maxIdx = LWL__MDLLIST_MAX_LISTS - 1U;

		uint_fast8_t listIdx = (uint_fast8_t)(maxIdx - lwl__portClz16(listMap));

		lwl_DlList * pList = &pMdlList->pLists[listIdx];

		/*
		 * The list map shows that this list has at least one node. The first
		 * node can be unlinked without checking if the list is empty.
		 */
		lwl_DlListNode * pFirst = lwl_dlListGetNextLink(&pList->sentinel);
		lwl__portAssert(pFirst != &pList->sentinel);

		lwl_DlListNode * pSecond = lwl_dlListGetNextLink(pFirst);
		pSecond->pPrev = &pList->sentinel;
		pList->sentinel.pNext = pSecond;

		// Mark that the node is not in any list anymore.
		lwl_dlListNodeInit(pFirst);

		pNode = (lwl_MdlListNode *)pFirst;

		if (pSecond == &pList->sentinel) {
			/*
			 * The last node was popped from this list. Clear the bit in the
			 * list map.
			 */
			pMdlList->listMap = (uint16_t)(listMap & ~(1U << listIdx));
		}
	}

	return pNode;
}

/** ****************************************************************************
 *
 * \brief		Check if the supplied node is in a list.
 *
 * \param[in]	pNode		The node to check.
 *
 * \retval		true		The node is in a list.
 * \retval		false		The node is not in a list.
 *
 ******************************************************************************/
inline bool lwl_mdlListIsNodeInList(
	const lwl_MdlListNode * pNode
) {
	lwl__portAssert(pNode != NULL);

	return lwl_dlListIsNodeInList(&pNode->dlListNode);
}

#endif /* LWL_MDLLIST_H_INCLUDED */
