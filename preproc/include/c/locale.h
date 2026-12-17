#ifndef _CARVE_LOCALE_H
#define _CARVE_LOCALE_H
struct lconv { char *decimal_point; };
{{EXT_OPEN}}struct lconv *localeconv(void);
{{EXT_CLOSE}}#endif
