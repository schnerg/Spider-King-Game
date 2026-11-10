#include "include/strings.h"


char * int_to_str( i32 num )
{
	i32 negitive = 1;
	i32 i = 0, remander, len = 0, n = num;
	char * str = NULL;
	if( n <= 0 )
		len++;
	
	if( n < 0 )
		negitive *= -1;
	
	for( n *= negitive; n != 0; n /= 10 )
		len++;

	str = calloc( len + 1, sizeof( char ) );	

	for( num *= negitive; i < len; i++ )
	{
		remander = num % 10;
		num /= 10;
		str[len - ( i + 1 )] = remander + '0';
	}
	if( negitive < 0 )
		str[0] = '-';

	if( len == 0 )
	{
		str[0] = '0';
		str[1] = '\0';
	}
	else
		str[len] = '\0';
	return str;
}
