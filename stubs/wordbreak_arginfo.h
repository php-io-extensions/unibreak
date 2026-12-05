/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: e298ccf0fd3fd6eb4541b215116f586c75d0c3fa */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_init_wordbreak, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_set_wordbreaks_utf8, 0, 4, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, lang, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, brks, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_set_wordbreaks_utf16 arginfo_set_wordbreaks_utf8

#define arginfo_set_wordbreaks_utf32 arginfo_set_wordbreaks_utf8

ZEND_FUNCTION(init_wordbreak);
ZEND_FUNCTION(set_wordbreaks_utf8);
ZEND_FUNCTION(set_wordbreaks_utf16);
ZEND_FUNCTION(set_wordbreaks_utf32);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(init_wordbreak, arginfo_init_wordbreak)
	ZEND_FE(set_wordbreaks_utf8, arginfo_set_wordbreaks_utf8)
	ZEND_FE(set_wordbreaks_utf16, arginfo_set_wordbreaks_utf16)
	ZEND_FE(set_wordbreaks_utf32, arginfo_set_wordbreaks_utf32)
	ZEND_FE_END
};

static void register_wordbreak_symbols(int module_number)
{
	REGISTER_LONG_CONSTANT("WORDBREAK_BREAK", WORDBREAK_BREAK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("WORDBREAK_NOBREAK", WORDBREAK_NOBREAK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("WORDBREAK_INSIDEACHAR", WORDBREAK_INSIDEACHAR, CONST_PERSISTENT);
}
