/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */
//헤더 가드
#ifndef __ASM_GENERIC_POSIX_TYPES_H
#define __ASM_GENERIC_POSIX_TYPES_H

//CPU 아키텍처별 long 자료형의 비트 크기를 정의하는 헤더 파일을 포함(CPU 아키텍처 및 ABI에 따라 달라지는 자료형 크기를 구분하기 위해 사용)
#include <asm/bitsperlong.h>

///1. long 관련 커널 자료형
//커널과 사용자 공간에서 공유하는 ABI관련 long 정수 자료형을 제공하기 위함
#ifndef __kernel_long_t
typedef long __kernel_long_t;  //부호가 있는 long 정수 자료형(크기는 대상 ABI에 따라 달라짐)
typedef unsigned long __kernel_ulong_t;  //부호가 없는 long 정수 자료형(음수를 표현하지 않는 정수형)
#endif

///2. 파일의 Inode 번호 관련 자료형
//이 자료형의 크기는 ABI에 따라 달라질수 있음(모든 파일 시스템의 Inode 번호가 반드시 이 자료형의 크기로 제한되는 것은 아님)
#ifndef __kernel_ino_t  //__kernel_ino_t : 파일 시스템의 Inode 번호를 표현하는 자료형
typedef __kernel_ulong_t __kernel_ino_t;  //__kernel_ulong_t : 부호없는 long 자료형
#endif

///3. 파일 모드 관련 자료형
//파일의 종류와 접근 권한 관련 정보를 커널 ABI에서 표현하기 위함(아키텍처별 정의가 존재한다면 공통 헤더의 정의는 사용되지 않음)
#ifndef __kernel_mode_t  //__kernel_mode_t : 파일 종류 및 접근 권한 등의 정보를 표현하는 자료형
typedef unsigned int __kernel_mode_t;  //unsigned int : 부호없는 정수 자료형(일반적인 Linux 환경에서는 32비트)
#endif

///4. 프로세스 식별자 관련 자료형
//커널 ABI에서 프로세스 식별자를 표현하는 자료형을 제공하기 위함
#ifndef __kernel_pid_t  //__kernel_pid_t : 프로세스 식별자(PID)를 표현하는 자료형
typedef int __kernel_pid_t;
#endif

//자료형은 IPC(프로세스간 통신) 관련 ABI 구조체에서 프로세스 식별자를 표현할때 사용(아키텍처별 헤더에서 다르게 정의할수 있음)
#ifndef __kernel_ipc_pid_t
typedef itn __kernel_ipc_pid_t;
#endif

///5. 사용자 및 그룹 식별자 관련 자료형
#ifndef __kernel_uid_t  //__kernel_uid_t : 사용자 식별자(UID)를 표현한는 자료형
typedef unsigned int __kernel_uid_t;
typedef unsigned int __kernel_gid_t;  //__kernel_gid_t : 그룹 식별자(GID)를 표현하는 자료형
#endif

///6. 마이크로초 단위 시간 자료형
#ifndef __kernel_suseconds_t  //__kernel_suseconds_t : 마이크로초 단위의 시간 값을 표현하는 자료형
typedef __kernel_long_t __kernel_suseconds_t;
#endif

///7. 디스크 주소 관련 자료형
#ifndef __kernel_daddr_t  //__kernel_daddr_t : 디스크 주소 또는 블록 주소 관련 값을 표현하는 전통적인 UNIX 자료형
typedef int __kernel_daddr_t;
#endif

///8. 32비트 UID 및 GID 자료형
#ifndef __kernel_uid32_t  //__kernel_uid32_t : 32비트 사용자 식별자 자료형
typedef unsigned int __kernel_uid32_t;
typedef unsigned int __kernel_gid32_t;  //__kernel_gid32_t : 32비트 그룹 식별자 자료형
#endif

///9. 이전 UID 및 GID 자료형(old라는 이름이 붙었다고 반드시 16비트 자료형이라는 의미는 아님)
#ifndef __kernel_old_uid_t  //__kernel_old_uid_t : 이전 ABI에서 사용하던 UID 자료형
typedef __kernel_uid_t __kernel_old_uid_t;
typedef __kernel_gid_t __kernel_old_uid_t;
#endif

///10. 이전 장치 식별자 자료형
#ifndef __kernel_old_dev_t  //__kernel_old_dev_t : 이전 Linux ABI에서 사용하던 장치 식별자 관련 자료형
typedef unsigned int __kernel_old_dev_t;
#endif

///11. 크기 및 포인터 차이 관련 자료형
#ifndef __kernel_size_t  //__kernel_size_t 매크로가 정의되지 않은 경우에만 내부 자료형을 정의
#if __BITS_PER_LONG != 64  //long 자료형이 64비트가 아니라면 아래의 자료형을 사용

//__kernel_size_t : 메모리 및 객체의 크기 등을 표현하는 부호없는 정수 자료형
typedef unsigned int __kernel_size_t;  
typedef __kernel_ssize_t;  //__kernel_ssize_t : 부호 있는 크기 관련 정수 자료형
typedef int __kernel_ptrdiff_t;  //__kernel_ptrdiff_t : 포인터 사이의 차이를 표현하는 부호 있는 정수 자료형
#else  //long 자료형의 크기가 64비트인 경우 다음 분기를 처리(일반적인 64비트 Linux LP64 환경에 해당)

//64비트 long 기반 자료형을 사용
typedef __kernel_ulong_t __kernel_size_t;  //__kernel_size_t : 부호 없는 long 자료형
typedef __kernel_long_t __kernel_ssize_t;  //__kernel_ssize_t : 부호 있는 long 자료형
typedef __kernel_long_t __kernel_ptrdiff_t;  //__kernel_ptrdiff_t : 부호 있는 long 자료형
#endif  //long 자료형의 비트 크기에 따른 조건부전처리 영역 종료
#endif  //__kernel_size_t 정의 여부에 따른 조건부 전처리 영역 종료

///12. 파일 시스템 식별자 관련 자료형
//파일 시스템을 식별하는 값을 구조체 형태로 표현하기 위함(이 값은 파일시스템 식별자)
#ifndef __kernel_fsid_t  //__kernel_fsid_t : 파일시스템 식별자(FSID)를 표현하는 자료형
typedef struct {
    int val[2];  //val[2] : int형 자료형의 원소 2개를 저장하는 배열
} __kernel_fsid_t;
#endif

///13. 파일 오프셋 관련 자료형
//파일 위치 관련 값을 표현하는 커널 ABI 자료형을 제공
typedef __kernel_long_t __kernel_off_t;  //__kernel_off_t : 파일 내부의 위치를 표현하는 자료형

//큰 파일의 위치 등을 표현하기 위한 64비트 오프셋 자료형을 제공
typedef long long __kernel_loff_t;  //__kernel_loff_t : long long 기반 64비트 정수 자료형

///14. 시간 관련 자료형
//기존 시간 관련 인터페이스와의 호환성을 유지하기 위함
typedef __kernel_long_t __kernel_old_time_t;  //__kernel_old_time_t : 이전 시간 관련 ABI 자료형

//이 자료형 자체는 시간의 저장형식만 정의(시간값의 기준이나 단위를 직접 지정하지 않음)
typedef __kernel_long_t __kernel_time_t;  //__kernel_time_t : 시간값을 표현하는 커널 ABI 자료형

//이 자료형의 선언만으로 모든 시간 관련 인터페이스의 Y2038문제가 해결되는 것은 아님
typedef long long __kernel_time_64_t;  //__kernel_time_64_t : 64비트 시간 값을 표현하는 자료형

//시간 측정과 관련된 값을 커널 ABI 자료형으로 표현(실제 틱의 길이는 관련 인터페이스의 정의에 따라 달라질수 있음)
typedef __kernel_long_t __kernel_clock_t;

///15. 타이머 및 클록 식별자 관련 자료형
//타이머를 식별하는 값을 커널 ABI에서 표현하기 위함(사용자 공간 라이브러리의 timer_t와 반드시 동일한 자료형인것은 아님)
typedef int __kernel_timer_t;  //__kernel_timer_t : POSIX 타이머 식별자 관련 커널 ABI 자료형

//시간 관련 시스템 콜에서 사용할 클록 종류를 지정하기 위함
typedef int __kernel_clockid_t;  //__kernel_clockid_t : 클록 종류를 식별하는 자료형

///16. 문자 주소 관련 포인터 자료형
//기존 UNIX 계열 인터페이스에서 사용하는 주소 관련 포인터 자료형을 제공
typedef char * __kernel_caddr_t;  //__kernel_caddr_t : 문자 자료형을 가리키는 포인터 자료형

///17. 16비트 UID 및 GID 자료형
//기존 16비트 UID 관련 ABI와의 호환성을 유지하기 위함
typedef unsigned short __kernel_uid16_t;  //__kernel_uid16_t : 16비트 사용자 식별자 자료형

//기존 16비트 GID 관련 ABI와의 호환성을 유지하기 위함
typedef unsigned short __kernel_gid16_t;

#endif  //#ifndef __ASM_GENERIC_POSIX_TYPES_H에 대응하는 헤더가드 종료