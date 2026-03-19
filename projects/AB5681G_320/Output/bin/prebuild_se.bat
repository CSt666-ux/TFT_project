@echo off

set scriptDir=%~dp0
rem set file 
set secure_mode_se_v1=%scriptDir%..\..\..\..\platform\libs\alipay_secure_sdk\fwk\secure_mode_se_v1\lib\fwk_secure_mode_se_rv32_bluetrum.lib
set secure_mode_se_v2=%scriptDir%..\..\..\..\platform\libs\alipay_secure_sdk\fwk\secure_mode_se_v2\lib\fwk_secure_mode_se_v2_rv32_bluetrum.lib
set secure_mode_se_use=%scriptDir%..\..\..\..\platform\libs\alipay_secure_sdk\fwk\secure_mode_se_use\lib\fwk_secure_mode_se_rv32_bluetrum.lib

if not exist "%secure_mode_se_use%\.." mkdir "%secure_mode_se_use%\.."

rem 上面的V1,2是阿里库那边的发过来的sdk命名就按他们的来,和se2.0 3.0没有直接关系
if "%1"=="SE_VERSION_V2" (
	echo "copy SE_VERSION_V2 file"
	copy  "%secure_mode_se_v1%" "%secure_mode_se_use%"
) else if "%1"=="SE_VERSION_V3" (
	echo "copy SE_VERSION_V3 file"
	copy "%secure_mode_se_v2%" "%secure_mode_se_use%"
) else (
    echo "paramters only can be SE_VERSION_V2 or SE_VERSION_V3"
    goto end
)

echo alipay sdk file copy successfully!

:end
