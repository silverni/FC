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
* $Name______: CanAAM_Callout.h$
* $ArVeri____: 1$
* FcVeri____: 1.0.1
* $Author____: nixianyin$
*
* $Configuration or generate Date,Time: 9:17 . 2021/11/11 $
**
**--------------------------------------------------------------------------------------------------------------------**
** MAY BE CHANGED BY USER [Yes/No]: Yes
**--------------------------------------------------------------------------------------------------------------------**
** DESCRIPTION:
** CanAAM driver callout header file
***********************************************************************************************************************/
#ifndef CANAAM_CALLOUT_H_
#define CANAAM_CALLOUT_H_

/***********************************************************************************************************************
**                        				Other Header File Inclusion                    								  **
***********************************************************************************************************************/
#include "CanAAM_Types.h"
/*other FC header file inclusion if necessary*/
#include "Cdd_CanAAM_Up_Cbk.h"
/***********************************************************************************************************************
**                 						Global Function Prototypes          					  		              **
***********************************************************************************************************************/
#define CANAAM_CODE_START
#include "CanAAM_MemMap.h"

extern void CanAAM_TxConfirmation(PduIdType TxPduId, Std_ReturnType Result);
extern void CanAAM_RxIndication(PduIdType RxPduId, const PduInfoType * PduInfoPtr);

/*Pdu CallOut*/
extern boolean	ComCallBack_GWAuthState_DBUS(PduIdType Id, const PduInfoType * Ptr);

/***********************************************************************************************************************
** Function Name	: CanAAM_CheckEcuModeIsFactoryMode
** Parameter[in]	: id: Pdu Id
** 					  const PduInfoType * ptr: Pdu data
** Parameter[out]	: None
** Return Value	  	: None
** Note				: None
** Description		: check
***********************************************************************************************************************/
extern boolean	CanAAM_CheckEcuModeIsFactoryMode(void);

#define CANAAM_CODE_STOP
#include "CanAAM_MemMap.h"

#endif /* CANAAM_CALLOUT_H_ */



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
