#ifndef PHDMERGE_H
#define PHDMERGE_H

/* Makes one sound bank out of several. Nobody calls these. */
int PhdMerge(void *out, void **phd, int num);
int BdMerge(void *out, void **phd, void **bd, int num);
void PhdBdMerge(void *phd_out, void *bd_out, void **phd, void **bd, int num);

#endif
