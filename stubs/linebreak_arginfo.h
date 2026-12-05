/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 3966f52465192143b490c950d95239cbb6b926ad */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_init_linebreak, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_set_linebreaks_utf8, 0, 4, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, lang, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, brks, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_set_linebreaks_utf16 arginfo_set_linebreaks_utf8

#define arginfo_set_linebreaks_utf32 arginfo_set_linebreaks_utf8

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_set_linebreaks_utf8_per_code_point, 0, 4, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, lang, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, brks, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_set_linebreaks_utf16_per_code_point arginfo_set_linebreaks_utf8_per_code_point

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_is_line_breakable, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, char1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, char2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, lang, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(init_linebreak);
ZEND_FUNCTION(set_linebreaks_utf8);
ZEND_FUNCTION(set_linebreaks_utf16);
ZEND_FUNCTION(set_linebreaks_utf32);
ZEND_FUNCTION(set_linebreaks_utf8_per_code_point);
ZEND_FUNCTION(set_linebreaks_utf16_per_code_point);
ZEND_FUNCTION(is_line_breakable);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(init_linebreak, arginfo_init_linebreak)
	ZEND_FE(set_linebreaks_utf8, arginfo_set_linebreaks_utf8)
	ZEND_FE(set_linebreaks_utf16, arginfo_set_linebreaks_utf16)
	ZEND_FE(set_linebreaks_utf32, arginfo_set_linebreaks_utf32)
	ZEND_FE(set_linebreaks_utf8_per_code_point, arginfo_set_linebreaks_utf8_per_code_point)
	ZEND_FE(set_linebreaks_utf16_per_code_point, arginfo_set_linebreaks_utf16_per_code_point)
	ZEND_FE(is_line_breakable, arginfo_is_line_breakable)
	ZEND_FE_END
};

static void register_linebreak_symbols(int module_number)
{
	REGISTER_LONG_CONSTANT("LINEBREAK_MUSTBREAK", LINEBREAK_MUSTBREAK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LINEBREAK_ALLOWBREAK", LINEBREAK_ALLOWBREAK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LINEBREAK_NOBREAK", LINEBREAK_NOBREAK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LINEBREAK_INSIDEACHAR", LINEBREAK_INSIDEACHAR, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LINEBREAK_INDETERMINATE", LINEBREAK_INDETERMINATE, CONST_PERSISTENT);
}
