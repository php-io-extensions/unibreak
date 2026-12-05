#include "runtime.h"
#include "../stubs/unibreakdef_arginfo.h"

ZEND_FUNCTION(ub_get_next_char_utf8)
{
	zend_string *s;
	zend_long len;
	zval *ip;
	size_t index;
	utf32_t ch;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(s)
		Z_PARAM_LONG(len)
		Z_PARAM_ZVAL(ip)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpub_text(s, len, sizeof(utf8_t), 1) || !phpub_index(ip, len, 3, &index)) {
		RETURN_THROWS();
	}
	ch = ub_get_next_char_utf8((const utf8_t *) ZSTR_VAL(s), (size_t) len, &index);
	ZEND_TRY_ASSIGN_REF_LONG(ip, (zend_long) index);
	RETURN_LONG((zend_long) ch);
}

ZEND_FUNCTION(ub_get_next_char_utf16)
{
	zend_string *s;
	zend_long len;
	zval *ip;
	size_t index;
	utf32_t ch;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(s)
		Z_PARAM_LONG(len)
		Z_PARAM_ZVAL(ip)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpub_text(s, len, sizeof(utf16_t), 1) || !phpub_index(ip, len, 3, &index)) {
		RETURN_THROWS();
	}
	ch = ub_get_next_char_utf16((const utf16_t *) ZSTR_VAL(s), (size_t) len, &index);
	ZEND_TRY_ASSIGN_REF_LONG(ip, (zend_long) index);
	RETURN_LONG((zend_long) ch);
}

ZEND_FUNCTION(ub_get_next_char_utf32)
{
	zend_string *s;
	zend_long len;
	zval *ip;
	size_t index;
	utf32_t ch;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(s)
		Z_PARAM_LONG(len)
		Z_PARAM_ZVAL(ip)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpub_text(s, len, sizeof(utf32_t), 1) || !phpub_index(ip, len, 3, &index)) {
		RETURN_THROWS();
	}
	ch = ub_get_next_char_utf32((const utf32_t *) ZSTR_VAL(s), (size_t) len, &index);
	ZEND_TRY_ASSIGN_REF_LONG(ip, (zend_long) index);
	RETURN_LONG((zend_long) ch);
}

void phpub_register_unibreakdef(int module_number)
{
	register_unibreakdef_symbols(module_number);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}
