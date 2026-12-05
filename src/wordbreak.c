#include "runtime.h"
#include "../stubs/wordbreak_arginfo.h"

ZEND_FUNCTION(init_wordbreak)
{
	ZEND_PARSE_PARAMETERS_NONE();

	init_wordbreak();
}

ZEND_FUNCTION(set_wordbreaks_utf8)
{
	zend_string *s, *lang = NULL;
	zend_long len, brks;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_STR(s)
		Z_PARAM_LONG(len)
		Z_PARAM_STR_OR_NULL(lang)
		Z_PARAM_LONG(brks)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpub_text(s, len, sizeof(utf8_t), 1)) {
		RETURN_THROWS();
	}
	set_wordbreaks_utf8((const utf8_t *) ZSTR_VAL(s), (size_t) len, lang ? ZSTR_VAL(lang) : NULL, (char *) (uintptr_t) brks);
}

ZEND_FUNCTION(set_wordbreaks_utf16)
{
	zend_string *s, *lang = NULL;
	zend_long len, brks;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_STR(s)
		Z_PARAM_LONG(len)
		Z_PARAM_STR_OR_NULL(lang)
		Z_PARAM_LONG(brks)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpub_text(s, len, sizeof(utf16_t), 1)) {
		RETURN_THROWS();
	}
	set_wordbreaks_utf16((const utf16_t *) ZSTR_VAL(s), (size_t) len, lang ? ZSTR_VAL(lang) : NULL, (char *) (uintptr_t) brks);
}

ZEND_FUNCTION(set_wordbreaks_utf32)
{
	zend_string *s, *lang = NULL;
	zend_long len, brks;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_STR(s)
		Z_PARAM_LONG(len)
		Z_PARAM_STR_OR_NULL(lang)
		Z_PARAM_LONG(brks)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpub_text(s, len, sizeof(utf32_t), 1)) {
		RETURN_THROWS();
	}
	set_wordbreaks_utf32((const utf32_t *) ZSTR_VAL(s), (size_t) len, lang ? ZSTR_VAL(lang) : NULL, (char *) (uintptr_t) brks);
}

void phpub_register_wordbreak(int module_number)
{
	register_wordbreak_symbols(module_number);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}
