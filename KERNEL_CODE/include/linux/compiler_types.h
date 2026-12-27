#ifndef __LINUX_COMPILER_TYPES_H
#define __LINUX_COMPILER_TYPES_H

//컴파일러가 특정 내장 함수를 지원하는지 검사하는 매크로가 없으면 대체 정의를 제공
#ifndef __has_builtin
#define __has_builtin(x) (0)
#endif

//토큰 붙이기(##) : 두 토큰을 하나로 합침(간접 매크로를 이용하면 인자 매크로가 먼저 확장될수 있음)
#define ___PASTE(a, b) a##b
#define __PASTE(a, b) ___PASTE(a, b)

//어셈블리 파일에서 포함할때 C 전용 문법이 처리되지 않도록 구분
#ifndef __ASSEMBLY__

//C23 이전 표준에서는 GCC의 _auto_type을 auto에 연결하여 타입 추론을 지원
#if __STDC_VERSION__ < 202311L
#define auto __auto_type
#endif

//BTF타입 태그를 사용할수 있는 구성인지 확인(조건을 만족하지 않으면 태그는 빈 매크로가 됨)
#if defined(CONFIG_DEBUG_INFO_BTF) && defined(CONFIG_PAHOLE_HAS_TAG) && \
    __has attribute(btf_type_tag) && !defined(__BINDGEN__)
#define BTF_TYPE_TAG(value) __attribute__((btf_type_tag(#value)))
#else
#define BTF_TYPE_TAG(value)  //빈 매크로
#endif

//정적 분석과 실행 문맥 검사를 위한 컴파일러 보조 정의를 가져옴
#include <linux/compiler-context-analysis.h>

//