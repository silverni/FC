
/***********************************************************************************************************************
**--------------------------------------------------------------------------------------------------------------------**
** Copyright (c) 2026 by G-Pulse.        All rights reserved.
** This software is copyright protected and proprietary to G-Pulse.
** G-Pulse grants to you only those rights as set out in the license conditions.
** All other rights remain with G-Pulse.
**--------------------------------------------------------------------------------------------------------------------**
**
* Administrative Information
* $Namespace_: ..\\ GWM_Bj$
* $Class_____: C$
* $Name______: GWM_Bj.c$
* $ArVeri____: 1$
* FcVeri____: 1.0.0
* $Author____: SN$
*
* $Configuration or generate Date,Time: 16:03 . 2026/03/04 $
**
**--------------------------------------------------------------------------------------------------------------------**
** MAY BE CHANGED BY USER [Yes/No]: Yes
**--------------------------------------------------------------------------------------------------------------------**
** DESCRIPTION:
** SOA_GwM_ActiveRoute/CanAAM_GwM_ActiveRoute接口实现，仅用于认证模块通知GwM激活指定通道路由
***********************************************************************************************************************/
#include "GwM.h"

#define CANAAM_CODE_START
#include "CanAAM_MemMap.h"
void SOA_GwM_ActiveRoute(uint8 ChannelId_u8, uint8 RouteState_en)
{

}

void CanAAM_GwM_ActiveRoute(uint8 ChannelId_u8, uint8 RouteState_en)
{
}
#define CANAAM_CODE_STOP
#include "CanAAM_MemMap.h"

/***********************************************************************************************************************
* $FcVer History:$
***********************************************************************************************************************/
