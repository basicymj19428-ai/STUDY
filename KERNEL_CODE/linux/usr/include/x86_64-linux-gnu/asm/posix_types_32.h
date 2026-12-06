/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */

//헤더가드(동일한 번역 단위에서 헤더 파일이 여러번 포함되더라도 내부 선언이 중복 처리 되지 않도록 함)
#ifndef _ASM_X86_POSIX_TYPES_32_H
#define _ASM_X86_POSIX_TYPES_32_H

//파일 모드를 표현하는 자료형을 정의
typedef unsigned short __kernel_mode_t;

//__kernel_mode_t 매크로를 자기 자신으로 정의
#define __kernel_mode_t __kernel_mode_t

//System V IPC(UNIX System V에서 도입된 프로세스 간 통신기능)에서 사용하는 프로세스 식별자 관련 자료형을 정의
typedef unsigned short __kernel_ipc_pid_t;

//__kernel_ipc_pid_t 자료형이 아키텍처 전용 헤더에서 이미 정의되었음을 나타내기 위한 매크로
#define __kernel_ipc_pid_t __kernel_ipc_pid_t

//사용자 식별자(User ID)자료형을 정의 
typedef unsigned short __kernel_uid_t;

//그룹 식별자(Group ID)자료형을 정의
typedef unsigned short __kernel_gid_t;

//__kernel_uid_t 매크로를 자기 자신으로 정의
#define __kernel_uid_t __kernel_uid_t

//이전 장치 식별자 자료형을 정의
typedef unsigned short __kernel_old_dev_t;

//__kernel_old_dev_t 매크로를 자기자신으로 정의
#define __kernel_old_dev_t __kernel_old_dev_t

//여러 CPU 아키텍처에서 공통으로 사용하는 POSIX 관련 자료형을 정의하는 헤더 파일
#include <asm-generic/posix_types.h>

//#ifndef _ASM_X86_POSIX_TYPES_32_H에 대응하는 헤더가드 종료
#endif