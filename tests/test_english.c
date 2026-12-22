#include "vmar_lss_en/english.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(void){
 const lss_mlng_profile *p=lss_en_profile();lss_mlng_result *r=NULL;vmar_lss_relation rel;
 CHECK(lss_mlng_validate_profile(p)==LSS_MLNG_OK);
 CHECK(lss_mlng_analyze(p,"en-test","Evidence may not confirm improvement.","What evidence confirms improvement?",&r)==0);
 CHECK(!strcmp(lss_mlng_intent(r),"evidence"));
 CHECK(vmar_lss_relation_count(lss_mlng_document(r))==1);
 CHECK(vmar_lss_relation_get(lss_mlng_document(r),0,&rel)==0);
 CHECK(!strcmp(rel.polarity,"negative")&&!strcmp(rel.modality,"possible"));
 lss_mlng_free(r);r=NULL;
 CHECK(lss_mlng_analyze(p,"en-test","Evidence doesn’t confirm improvement.","Does evidence confirm improvement?",&r)==0);
 CHECK(vmar_lss_relation_get(lss_mlng_document(r),0,&rel)==0&&!strcmp(rel.polarity,"negative"));
 lss_mlng_free(r);r=NULL;
 CHECK(lss_mlng_analyze(p,"en-test","Evidence confirms. Strategy reduces error.","Why?",&r)==0);
 CHECK(lss_mlng_unresolved_count(r)==1&&vmar_lss_relation_count(lss_mlng_document(r))==1);
 lss_mlng_free(r);puts("LSS-H10 English PASS");return 0;
}
