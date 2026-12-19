/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */

//헤더가드
#ifndef _ASM_X86_POSIX_TYPES_64_H
#define _ASM_X86_POSIX_TYPES_64_H

///1. 이전 사용자 식별(UID)자료형 정의
//과거 16비트 UID를 사용하던 Linux ABI와의 호환성을 유지하기 위함
typedef unsigned short __kernel_old_uid_t;  //__kernel_old_uid_t : 과거 Linux ABI에서 사용하는 UID 자료형

///2. 이전 그룹 식별자(GID)자료형 정의
//과거 16비트 GID를 사용하던 Linuxx ABI와의 호환성을 유지하기 위함
typedef unsigned short __kernel_old_gid_t;

///3. 이전 UID 및 GID 자료형의 중복 정의 방지
//자기 자신을 참조하는 매크로이지만 전처리 가정에서 무한히 치환되지는 않음
#define __kernel_old_uid_t __kernel_old_uid_t

///4. 이전 장치 식별자(Device ID) 자료형 정의
//x86-64 ABI에서 사용하는 이전 장치 식별자 자료형의 크기와 메모리 배치를 유지하기 위함
typedef unsigned long __kernel_old_dev_t;  //__kernel_old_dev_t : 과거 Linux ABI에서 사용하던 장치 식별자 관련 자료형

///5. 이전 장치 식별자 자료형의 중복 정의 방지
#define __kernel_old_dev_t __kernel_old_dev_t

///6. 아키텍처 공통 POSIX 자료형 헤더 포함
//여러 CPU 아키텍처에서 공통으로 사용하는 POSIX 관련 자료형을 정의하는 헤더 파일
#include <asm-generic/posix_types.h>

#endif  //#ifndef _ASM_X86_POSIX_TYPES_64_H에 대응하는 헤더가드 종료