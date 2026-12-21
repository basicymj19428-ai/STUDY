/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */
//Linux 커널에서 사용하는 상수 관련 매크로를 정의

///1. 헤더가드
#ifndef _LINUX_CONST_H
#define _LINUX_CONST_H

///2. C언어와 어셈블리 언어의 상수 처리
#ifdef __ASSEMBLY__

//어셈블리 코드에서 C언어의 정수 접미사를 추가하지 않도록 하기 위함
#define _AC(X, Y) X  //X : 정수 상수 또는 표현식, Y : 자료형 접미사(Y를 사용하지 않고 X만 반환)

//어셈블리 코드에서 C언어의 형변환 문법을 사용하지 않도록 하기 위함
#define _AT(T, X) X  //T : 변환할 자료형, X : 변환 대상 표현식(T를 사용하지 않고 X만 반환)

///3. C언어 환경에서 사용하는 상수 처리
//__ASSEMBLY__가 정의되지 않은 경우 C언어용 매크로를 사용
#else

//X##Y로 결합된 결과는 유효한 전처리 토큰이어야 함(## 연산자의 피연산자는 일반적인 매크로 인자 확장 규칙과 다르게 처리)
#define __AC(X, Y) (X##Y)  //__AC(X, Y) : 정수상수와 자료형 접미사를 결합하는 매크로

//매크로 인자 확장과 토큰 결합을 올바른 순서로 처리하기 위함
#define _AC(X,Y) __AC(X, Y)  //_AC(X,Y) : __AC(X,Y)를 호출하는 매크로

//특정 자료형이 필요한 표현식에서 명시적으로 형변환 할수 있도록 함
#define _AT(T, X)  ((T) (X))  //_AT(T, X) : 표현식 X를 지정한 자료형 T로 변환

#endif  //C언어와 어셈블리 언어를 구분하는 조건부 전처리 영역 종료

///4. 부호 없는 정수 상수 관련 매크로
//unsigned long 형식의 정수 상수를 C와 어셈블리에서 공통된 매크로로 표현
#define _UL(x) (_AC(x, UL))  //_UL(x) : 정수 상수에 UL 접미사를 적용, _AC(x, UL) : C언어에서 X와 UL 결합

//unsigned long long 형식의 정수 상수를 생성하기 위함
#define _ULL(x) (_AC(x, ULL))  //_ULL(x) : 정수 상수에 ULL 접미사를 적용

///5. 비트 마스크 생성 매크로
//특정 비트 하나만 1로 설정된 비트 마스크를 생성하기 위함
#define _BITUL(x) (_UL(1) << (X))  //_BITUL : unsigned long 형식의 비트 마스크를 생성

//64비트 정수에서 특정 비트를 선택하기 위한 비트 마스크를 생성
#define _BITULL(X) (ULL(1) << (X))  //_BITULL(X) : unsigned long long 형식의 비트 마스크를 생성

///6. 메모리 정렬 관련 매크로
//메모리 주소나 데이터 크기를 지정한 정렬 단위에 맞추기 위함
//__ALIGN_KERNEL(x, a) : 값 x를 지정한 정렬단위 a의 배수로 올림 정렬
#define __ALIGN_KERNEL(x, a) __ALIGN_KERNEL_MASK(x, (__typeof__(x))(a) -1)

//메모리 주소, 버퍼 크기 등을 정렬 경계에 맞추기 위함
//__ALIGN_KERNEL_MASK(x, mask) : 비트 마스크를 이용하여 값을 올림 정렬
#define __ALIGN_KERNEL_MASK(x, mask) ((x) + (mask) & ~(mask))

///7. 정수 나눗셈 올림 관련 매크로
//나눗셈 결과에 나머지가 존재하면 필요한 다누이의 개수를 하나더 확보하기 위함
#define __KERNEL_DIV_ROUND_UP(n, d) ((n) + (d) - 1 / (d))

#endif  //#ifndef _LINUX_CONST_H에 대응하는 헤더 가드 종료