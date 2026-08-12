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

int	ft_atoi(const char *nptr)
{
	int		i;
	int		sign;
	long	result;

	i = 0;
	sign = 1;
	result = 0;
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == 32)
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			sign = -1;
		i++;
	}
    while(nptr[i] != '\0')
    {
    	if (nptr[i] >= '0' && nptr[i] <= '9')
    	{
    		result = result * 10 + (nptr[i] - '0');
    		i++;
    	}
        else
            return 0;
    }
	return (result * sign);
}