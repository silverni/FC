/***********************************************************************************************************************
**--------------------------------------------------------------------------------------------------------------------**
** Copyright (c) 2021 by G-Pulse.		All rights reserved.
** This software is copyright protected and proprietary to G-Pulse.
** G-Pulse grants to you only those rights as set out in the license conditions.
** All other rights remain with G-Pulse.
**--------------------------------------------------------------------------------------------------------------------**
**
* Administrative Information
* Namespace_: ..\ CanAAM
* Class_____: C
* Name______: CANAAM_Callout.c
* ArVeri____: 1
* FcVeri____: 1.0.1
* Author____: nixianyin
*
* Configuration or generate Date,Time: 9:17 . 2021/11/11 
**
**--------------------------------------------------------------------------------------------------------------------**
** MAY BE CHANGED BY USER [Yes/No]: Yes
**--------------------------------------------------------------------------------------------------------------------**
** DESCRIPTION:
** CanAAM driver callout source file
***********************************************************************************************************************/

/***********************************************************************************************************************
**											Other Header File Inclusion												  **
***********************************************************************************************************************/
#include "CanAAM_Cbk.h"
#include "Gp_DiagProxy_Parameter.h"

/***********************************************************************************************************************
**                        					  Macro Definition                        								  **
***********************************************************************************************************************/


/***********************************************************************************************************************
**                        					 Typedef Definition                        								  **
***********************************************************************************************************************/

/***********************************************************************************************************************
**                   					Static Local Variables Definition    						          		  **
***********************************************************************************************************************/

/***********************************************************************************************************************
**                						Static Local Function Declaration    					        		      **
***********************************************************************************************************************/
#define CANAAM_CODE_START
#include "CANAAM_MemMap.h"

#define CANAAM_CODE_STOP
#include "CANAAM_MemMap.h"

/***********************************************************************************************************************
**                 							  Function Source Code          					  		              **
***********************************************************************************************************************/
#define CANAAM_CODE_START
#include "CANAAM_MemMap.h"
/***********************************************************************************************************************
** Function Name	: ComCallBack_GWAuthState_DBUS
** Parameter[in]	: id: Pdu Id 
** 					  const PduInfoType * ptr: Pdu data
** Parameter[out]	: None
** Return Value	  	: None
** Note				: None
** Description		: This API is 
***********************************************************************************************************************/
boolean	ComCallBack_GWAuthState_DBUS(PduIdType Id, const PduInfoType * Ptr)
{
    Ptr->SduDataPtr[0U] = 1U;
	Ptr->SduDataPtr[1U] = 0U;
	Ptr->SduDataPtr[2U] = 0U;
	Ptr->SduDataPtr[3U] = 0U;
	Ptr->SduDataPtr[4U] = 0U;
	Ptr->SduDataPtr[5U] = 0U;
	Ptr->SduDataPtr[6U] = 0U;
	Ptr->SduDataPtr[7U] = 0U;

	return TRUE;
}
/***********************************************************************************************************************
** Function Name	: ComCallBack_GWAuthState_0x8E_DBUS
** Parameter[in]	: Id: Pdu Id 
** 					  const PduInfoType * Ptr: Pdu data
** Parameter[out]	: None
** Return Value	  	: None
** Note				: None
** Description		: This API is 
***********************************************************************************************************************/
boolean	ComCallBack_TesterAuthCmd_0x301_DBUS(PduIdType Id, const PduInfoType * Ptr)
{
	return TRUE;
}
/***********************************************************************************************************************
** Function Name	: ComCallBack_GWAuthState_0x8E_DBUS
** Parameter[in]	: Id: Pdu Id 
** 					  const PduInfoType * Ptr: Pdu data
** Parameter[out]	: None
** Return Value	  	: None
** Note				: None
** Description		: This API is 
***********************************************************************************************************************/
boolean	ComCallBack_GWAuthResult_0x351_DBUS(PduIdType Id, const PduInfoType * Ptr)
{
	return TRUE;
}

/***********************************************************************************************************************
** Function Name	: CanAAM_CheckEcuModeIsFactoryMode
** Parameter[in]	: id: Pdu Id
** 					  const PduInfoType * ptr: Pdu data
** Parameter[out]	: None
** Return Value	  	: None
** Note				: None
** Description		: check
***********************************************************************************************************************/
boolean	CanAAM_CheckEcuModeIsFactoryMode(void)
{
	boolean Ret_b = FALSE;
	if(Dcm_DspQsAppDynData_vtst.Did_0C04_QsData[0U] == Gp_DID_0C04_MANNUFACTOR_MODE)
	{
		Ret_b = TRUE;
	}
	else
	{

	}
	return Ret_b;
}


#define CANAAM_CODE_STOP
#include "CANAAM_MemMap.h"

/***********************************************************************************************************************
* ArchiVer History:
V1
This module manages Can Authoried and Access
***********************************************************************************************************************/


/***********************************************************************************************************************
* FcVer History:
1.0.0:
2025.12.20: initialization version
***********************************************************************************************************************/


