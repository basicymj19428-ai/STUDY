/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */

//32비트 x86아키텍처인지 확인(__i386__ : 32비트 x86을 대상으로 컴파일할때 일반적으로 정의되는 컴파일러 매크로)
#ifdef __i386__  

//32비트 x86 ABI에 맞는 자료형을 제공
#include <asm/posix_types_32.h>

//__i386__ 조건이 거짓인 경우 __ILP32__ 매클로가 정의되어 있는지 확인
#elif defined(__ILP32__)

//일반적인 64비트 x86 환경과 구분하여 x32 ABI에 적합한 자료형을 제공
#include <asm/posix_types_x32.h>

//앞의 두 조건이 모두 거짓인 경우 마지막 분기를 처리
#else

//64비트 x86 ABI에 적합한 POSIX 자료형을 제공
#include <asm/posix_types_64.h>

#endif  //#ifdef __i386__에 대응하는 아키텍처 및 ABI에 대한 조건부 전처리 종료