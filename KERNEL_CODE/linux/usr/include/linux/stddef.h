/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */

//헤더 가드
#ifndef _LINUX_STDDEF_H
#define _LINUX_STDDEF_H

//__always_inline 매크로가 정의되어 있는지 확인(실제 함수 인라인을 강제하지는 않음)
#ifndef __always_inline
#define __always_inline __inline__
#endif

//C와 C++의 익명 공용체 및 구조체 선언 규칙 차이를 고려하여 구조체 태그를 조건부로 사용하기 위함
#ifndef __cplusplus

//C언어 환경
#define __struct_group_tag(TAG) TAG

//C++ 언어 환경
#else
#define __struct_group_tag(TAG)
#endif

//기존 구조체 멤버에 직접 접근하는 방식은 유지하며 동시에 관련 멤버를 하나의 구조체 그룹으로 관리
//공용체 내부의 두 구조체는 별도의 메모리 공간을 사용하는것이 아닌 동일한 공간을 공유(구조체가 두개 선언되어도 데이터가 두번 저장되는 것 X)
#define __struct_group(TAG, NAME, ATTRS, MEMBERS...) \
    union{\
        struct { MEMBERS } ATTRS;  //이름없는 익명 구조체(구조체의 멤버에 직접 접근할수 있도록 함)
        struct __struct_groupt_tag(TAG) { MEMBERS } ATTRS NAME;  //NAME으로 지정한 이름을 가진 구조체 멤버
    } ATTRS

//C++ 컴파일 환경인지 확인(C와 C++에서는 빈 구조체의 크기와 언어 규칙이 다르므로 조건부전처리를 통해 구현을 구분)
#ifdef __cplusplus

//크기가 0인 배열은 표준 C++ 배열 문법이 아니라 GCC등에서 지원하는 확장 기능
#define __DECLARE_FLEX_ARRAY(T, member)\  //__DECLARE_FLEX_ARRAY : 배열 멤버의 이름
    T member[0]  //원소 개수가 0인 배열 선언(일반적인 배열처럼 선언 자체에 원소 저장공간을 확보하지 않은형태로 사용)

//C++이 아닌 C언어 환경에서 처리하는 분기
#else

//빈 구조체와 익명 구조체를 사용하는 이 구현은 표준 C문법만으로 구성된것이 아니며 컴파일러 확장 기능을 활용
#define __DECLARE_FLEX_ARRAY(TYPE, NAME) \  //공용체 내부에서도 사용할수 있는 유연한 배열 멤버를 선언하는 매크로
    struct { \
        struct{ } __empty_ ## NAME; \  //__empty_ ## NAME : 전처리기의 토큰 결합 연산자를 사용하여 멤버 이름을 만듦
        TYPE NAME[]; \  //TYPE NAME[] : 크기를 명시하지 않은 유연한 배열멤버로 구조체의 마지막 멤버로 선언
    }

#endif  //C와 C++ 환경에 따른 조건부 전처리 영역 종료

//배열의 길이를 검사하거나 배열 접근 범위를 제한하는 기능을 제공하지 않음(실제 길이 검사 기능은 __counted_by 정의가 있을때 활용할수 있음)
#ifndef __counted_by  //__counted_by : 유연한 배열 멤버의 원소 개수를 나타내는 구조체 멤버와 연결하기 위한 매크로
#define __counted_by(m)  //m : 배열의 원소 개수를 저장하는 멤버 이름
#endif

#endif  //#ifndef _LINUX_STDDEF_H에 대응하는 헤더 가드 종료