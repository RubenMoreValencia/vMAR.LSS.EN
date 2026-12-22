#include "vmar_lss_en/english.h"
#include <stdio.h>
#include <string.h>
const lss_mlng_profile *lss_pilot_es(void);
int main(int argc,char **argv){
 const lss_mlng_profile *p[]={lss_en_profile(),lss_pilot_es()};
 if(argc>1&&!strcmp(argv[1],"cues")){
  puts("lang\tphrase\tintent\tpriority");
  for(int j=0;j<2;j++)for(size_t i=0;i<p[j]->cue_count;i++)
   printf("%s\t%s\t%s\t%u\n",p[j]->contract.language,p[j]->cues[i].phrase,p[j]->cues[i].intent,p[j]->cues[i].priority);
 }else{
  puts("lang\tform\tlemma\tpos\tflags\tconcept\trelation");
  for(int j=0;j<2;j++)for(size_t i=0;i<p[j]->entry_count;i++){
   const lss_mlng_entry *e=&p[j]->entries[i];
   printf("%s\t%s\t%s\t%d\t%u\t%s\t%s\n",p[j]->contract.language,e->form,e->lemma,e->pos,e->flags,e->concept,e->relation);
  }
 }return 0;
}
