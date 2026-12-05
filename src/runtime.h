#ifndef PHPUB_RUNTIME_H
#define PHPUB_RUNTIME_H

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

#include "php.h"
#include "php_unibreak.h"
#include <unibreakbase.h>
#include <unibreakdef.h>
#include <linebreak.h>
#include <wordbreak.h>
#include <graphemebreak.h>

/* The text of parameter arg_num for a call that reads len code units of unit bytes from it: false, with a
 * ValueError, when len is negative or the units run past the string. */
bool phpub_text(zend_string *s, zend_long len, size_t unit, uint32_t arg_num);
/* The index a ub_get_next_char_* call starts at, read from the reference ip (parameter arg_num): false, with
 * a TypeError when it is not an int, or a ValueError when it lies outside 0 to len. */
bool phpub_index(zval *ip, zend_long len, uint32_t arg_num, size_t *index);

#ifdef PHPUB_PROBES
bool phpub_probe_off(const char *id);
# define PHPUB_PROBE_OFF(id) phpub_probe_off(id)
#else
# define PHPUB_PROBE_OFF(id) 0
#endif

void phpub_register_unibreakdef(int module_number);
void phpub_register_linebreak(int module_number);
void phpub_register_wordbreak(int module_number);
void phpub_register_graphemebreak(int module_number);

#endif
