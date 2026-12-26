#pragma once
// c_linkage_declaration_macros
#ifdef __cplusplus
#define __BEGIN_DECLS extern "C" {
#define __END_DECLS }
#else
#define __BEGIN_DECLS
#define __END_DECLS
#endif
// common_compiler_attribute_macros
#ifndef __unused
#define __unused
#endif
#ifndef __P
#define __P(protos) protos
#endif