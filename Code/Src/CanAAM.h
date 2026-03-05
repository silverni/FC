/***********************************************************************************************************************
**--------------------------------------------------------------------------------------------------------------------**
** Copyright (c)  2021 by G-Pulse.		All rights reserved.
** This software is copyright protected and proprietary to G-Pulse.
** G-Pulse grants to you only those rights as set out in the license conditions.
** All other rights remain with G-Pulse.
**--------------------------------------------------------------------------------------------------------------------**
**
* Administrative Information
* $Namespace_: ..\ CanAAM$
* $Class_____: C$
* $Name______: CanAAM.c$
* $ArVeri____: 1$
* FcVeri____: 1.0.1
* $Author____: nixianyin$
**
**--------------------------------------------------------------------------------------------------------------------**
** MAY BE CHANGED BY USER [Yes/No]: No
**--------------------------------------------------------------------------------------------------------------------**
** DESCRIPTION:
** CanAAM driver header file
***********************************************************************************************************************/
#ifndef CANAAM_H_
#define CANAAM_H_

#include "Std_Types.h"

/***********************************************************************************************************************
**                        				Other Header File Inclusion                    								  **
***********************************************************************************************************************/
#include "CanAAM_Types.h"

/***********************************************************************************************************************
**                 						Global Function Prototypes          					  		              **
***********************************************************************************************************************/
#define CANAAM_CODE_START
#include "CanAAM_MemMap.h"

/***********************************************************************************************************************
** Function Name	: CanAAM_Init
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: initialization
***********************************************************************************************************************/
extern void	CanAAM_Init(void);
/***********************************************************************************************************************
** Function Name	: CanAAM_AnyPduRxIndication
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: Mailbox:    NetworkId
** 					  PduInfoPtr: Message Info
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
extern void CanAAM_AnyPduRxIndication(const Can_HwType * Mailbox, const PduInfoType * PduInfoPtr);
/***********************************************************************************************************************
** Function Name	: CanAAM_GetAuthorizedState
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
extern uint8 CanAAM_GetAuthorizedState(uint8 ChannelIdx_u8);
/***********************************************************************************************************************
** Function Name	: CanAAM_MainFunction
** Service ID		: None
** Sync/Async		: Synchronous
** Reentrancy		: Non_Reentrancy
** Parameter[in]	: None
** Parameter[inout]	: None
** Parameter[out]	: None
** Return Value		: void
** Description		: Polling task
***********************************************************************************************************************/
extern void CanAAM_MainFunction(void);

#define CANAAM_CODE_STOP
#include "CanAAM_MemMap.h"

#endif /* CANAAM_H_ */

/***********************************************************************************************************************
* $ArchiVer History:$
V1
This module manages Can Authoried and Access
***********************************************************************************************************************/


/***********************************************************************************************************************
* $FcVer History:$
1.0.0:
2025.12.20: initialization version
***********************************************************************************************************************/
