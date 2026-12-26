#ifndef VMAR_LSS_EN_ENGLISH_H
#define VMAR_LSS_EN_ENGLISH_H
#include "vmar_lss_multilingue/multilingue.h"
#ifdef __cplusplus
extern "C" {
#endif
#define LSS_EN_VERSION "0.2.1-h22-candidate"
/* Immutable, process-lifetime curated English pilot profile. */
const lss_mlng_profile *lss_en_profile(void);
lss_mlng_status lss_en_analyze(const char *document_id,const char *source,
 const char *question,lss_mlng_result **out);
#ifdef __cplusplus
}
#endif
#endif
