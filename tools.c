#include <unistd.h>

int	ft_isdigit(char *s)
{
    if(!s || s[0] == '\0')
        return (0);
    for(int i = 0; s[i] != '\0'; i++)
    {
	    if (s[i] >= '0' && s[i] <= '9')
	    	return (1);
    }
	return (0);
}

char	*ft_tolower(char *s)
{
    if (!s)
        return (0);
    for(int i = 0; s[i] != '\0'; i++)
    {
	    if (s[i] >= 'A' && s[i] <= 'Z')
		    s[i] += 32;
    }
	return (s);
}
