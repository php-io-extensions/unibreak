#include "runtime.h"
#include "../stubs/linebreak_arginfo.h"

ZEND_FUNCTION(init_linebreak)
{
	ZEND_PARSE_PARAMETERS_NONE();

	init_linebreak();
}

ZEND_FUNCTION(set_linebreaks_utf8)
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
	set_linebreaks_utf8((const utf8_t *) ZSTR_VAL(s), (size_t) len, lang ? ZSTR_VAL(lang) : NULL, (char *) (uintptr_t) brks);
}

ZEND_FUNCTION(set_linebreaks_utf16)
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
	set_linebreaks_utf16((const utf16_t *) ZSTR_VAL(s), (size_t) len, lang ? ZSTR_VAL(lang) : NULL, (char *) (uintptr_t) brks);
}

ZEND_FUNCTION(set_linebreaks_utf32)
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
	set_linebreaks_utf32((const utf32_t *) ZSTR_VAL(s), (size_t) len, lang ? ZSTR_VAL(lang) : NULL, (char *) (uintptr_t) brks);
}

ZEND_FUNCTION(set_linebreaks_utf8_per_code_point)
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
	RETURN_LONG((zend_long) set_linebreaks_utf8_per_code_point((const utf8_t *) ZSTR_VAL(s), (size_t) len, lang ? ZSTR_VAL(lang) : NULL, (char *) (uintptr_t) brks));
}

ZEND_FUNCTION(set_linebreaks_utf16_per_code_point)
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
	RETURN_LONG((zend_long) set_linebreaks_utf16_per_code_point((const utf16_t *) ZSTR_VAL(s), (size_t) len, lang ? ZSTR_VAL(lang) : NULL, (char *) (uintptr_t) brks));
}

ZEND_FUNCTION(is_line_breakable)
{
	zend_long char1, char2;
	zend_string *lang = NULL;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(char1)
		Z_PARAM_LONG(char2)
		Z_PARAM_STR_OR_NULL(lang)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(is_line_breakable((utf32_t) char1, (utf32_t) char2, lang ? ZSTR_VAL(lang) : NULL));
}

void phpub_register_linebreak(int module_number)
{
	register_linebreak_symbols(module_number);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}
