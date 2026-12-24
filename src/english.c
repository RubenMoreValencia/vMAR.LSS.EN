#include "vmar_lss_en/english.h"
#define N(f,l,feat,c) {f,l,feat,c,"",LSS_MLNG_NOUN,0}
#define V(f,l,feat,rel) {f,l,feat,"",rel,LSS_MLNG_VERB,0}
#define A(f,l,flags) {f,l,"", "", "",LSS_MLNG_AUX,flags}
#define P(f,flags) {f,f,"", "", "",LSS_MLNG_PARTICLE,flags}
#define PRO(f) {f,f,"", "", "",LSS_MLNG_PRONOUN,0}
/* Curated pilot forms. Concept identifiers are contextual alignment proposals. */
static const lss_mlng_entry entries[]={
 N("evidence","evidence","number=singular","evidence"),
 N("improvement","improvement","number=singular","improvement"),
 N("process","process","number=singular","process"),
 N("processes","process","number=plural","process"),
 N("strategy","strategy","number=singular","strategy"),
 N("strategies","strategy","number=plural","strategy"),
 N("memory","memory","","memory"),N("learning","learning","","learning"),
 N("adjustment","adjustment","","adjustment"),N("error","error","number=singular","error"),
 N("errors","error","number=plural","error"),N("control","control","","control"),
 N("review","review","","review"),N("water","water","","water"),
 N("rain","rain","","rain"),N("soil","soil","","soil"),N("energy","energy","","energy"),
 N("students","student","number=plural","student"),N("student","student","number=singular","student"),
 N("concentration","concentration","","concentration"),N("risk","risk","number=singular","risk"),
 N("risks","risk","number=plural","risk"),N("quality","quality","","quality"),
 N("result","result","number=singular","result"),N("results","result","number=plural","result"),
 V("confirm","confirm","form=base","validation"),V("confirms","confirm","tense=present;person=3;number=singular","validation"),
 V("confirmed","confirm","tense=past","validation"),
 V("reduce","reduce","form=base","reduction"),V("reduces","reduce","tense=present;person=3;number=singular","reduction"),
 V("reduced","reduce","tense=past","reduction"),
 V("improve","improve","form=base","improvement"),V("improves","improve","tense=present;person=3;number=singular","improvement"),
 V("activate","activate","form=base","activation"),V("activates","activate","tense=present;person=3;number=singular","activation"),
 V("support","support","form=base","support"),V("supports","support","tense=present;person=3;number=singular","support"),
 V("affect","affect","form=base","influence"),V("affects","affect","tense=present;person=3;number=singular","influence"),
 V("show","show","form=base","evidence"),V("shows","show","tense=present;person=3;number=singular","evidence"),
 V("increase","increase","form=base","increment"),V("increases","increase","tense=present;person=3;number=singular","increment"),
 A("do","do",0),A("does","do",0),A("did","do",0),A("is","be",0),A("are","be",0),
 A("may","may",LSS_MLNG_MODAL),A("might","might",LSS_MLNG_MODAL),A("can","can",LSS_MLNG_MODAL),
 A("could","could",LSS_MLNG_MODAL),A("doesn't","do",LSS_MLNG_NEG),A("didn't","do",LSS_MLNG_NEG),
 A("can't","can",LSS_MLNG_NEG|LSS_MLNG_MODAL),
 P("not",LSS_MLNG_NEG),P("never",LSS_MLNG_NEG),P("and",LSS_MLNG_BOUNDARY),P("but",LSS_MLNG_BOUNDARY),
 P("the",0),P("a",0),P("an",0),P("what",0),P("which",0),P("why",0),P("how",0),P("when",0),
 PRO("it"),PRO("they"),PRO("we"),PRO("he"),PRO("she")
};
static const lss_mlng_cue cues[]={
 {"what evidence","evidence",30},{"which evidence","evidence",30},{"why","causality",20},
 {"when","temporality",20},{"how","process",20},{"what changes","transformation",25},
 {"what","information",10},{"which","information",10},{"does","verification",5},{"did","verification",5}
};
static const lss_mlng_profile profile={
 {"lss.en.pilot.v1","en","1","latin_lower_preserve_v1","latin_words_v1",
  "curated_forms_v1","bounded_svo_v1","curated_relations_v1","lss.en.pilot.resources.v1"},
 entries,sizeof entries/sizeof entries[0],cues,sizeof cues/sizeof cues[0],LSS_MLNG_SVO,5,0
};
const lss_mlng_profile *lss_en_profile(void){return &profile;}

lss_mlng_status lss_en_analyze(const char *id,const char *source,const char *question,lss_mlng_result **out){
 return lss_mlng_analyze(lss_en_profile(),id,source,question,out);
}
