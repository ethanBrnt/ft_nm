/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eburnet <eburnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/12 11:51:06 by eburnet           #+#    #+#             */
/*   Updated: 2026/06/02 16:45:30 by eburnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_nm.h"
uint16_t e_type;
bool g;
bool p;
bool r;
bool u;

char *padding_management(int st_value, char type, bool is_32)
{
    int bits = 16;
	char *padding = malloc(sizeof(char) * 17);
	if (!padding)
		return (NULL);
	if (is_32)
		bits = 8;
	memset(padding, '0', bits);
	padding[bits] = '\0';
	int len = 0;
	unsigned long addr = st_value;
	if (st_value == 0)
		len = 1;
	while (addr > 0)
	{
		addr = addr / 16;
		len++;
	}
	memset(padding + (bits - len), '\0', 1);
	if (type == 'U' || type == 'w')
		memset(padding, ' ', bits);
	return (padding);
}

void *parsing_mmaping(int argc, char *arg, int opt_nbr)
{
	if (argc - opt_nbr < 2)
		arg = "a.out";
	else if (argc - opt_nbr >= 2)
	{
		if (arg == NULL || ft_strncmp(arg, "", 1) == 0)
			return (NULL);
	}
	int fd_file = open(arg, O_RDONLY);
	if (fd_file < 0)
	{
		ft_putstr_fd("ft_nm: '", 2);
		ft_putstr_fd(arg, 2);
		perror("'");
		return (NULL);
	}
	fd_file = open(arg, O_RDONLY | __O_NOFOLLOW);
	if (fd_file < 0)
	{
		ft_putstr_fd("ft_nm: ", 2);
		ft_putstr_fd(arg, 2);
		ft_putstr_fd(": no symbols\n", 2);
		return (NULL);
	}
	struct stat fstat_res;
	fstat(fd_file, &fstat_res);
	if (!S_ISREG(fstat_res.st_mode))
	{
		ft_putstr_fd("ft_nm: Warning: '", 2);
		ft_putstr_fd(arg, 2);
		ft_putstr_fd("' is a directory\n", 2);
		return (NULL);
	}
	int file_length = fstat_res.st_size;
	void *ptr = mmap(NULL, file_length, PROT_READ, MAP_PRIVATE, fd_file, 0);
	if (ptr == MAP_FAILED)
		return (ft_putstr_fd("ft_nm: mmap failed\n", 2), NULL);
	return (ptr);
}

void printhelp(char option)
{
	ft_putstr_fd("ft_nm: invalid option -- '", 2);
	write(2, &option, 1);
	ft_putstr_fd("'\n", 2);
	ft_putstr_fd("Usage: nm [option(s)] [file(s)]\n", 2);
	ft_putstr_fd(" List symbols in [file(s)] (a.out by default).\n", 2);
	ft_putstr_fd(" The options are:\n", 2);
	ft_putstr_fd("  -g          Display only external symbols\n", 2);
	ft_putstr_fd("  -p          Do not sort the symbols\n", 2);
	ft_putstr_fd("  -r          Reverse the sense of the sortn\n", 2);
	ft_putstr_fd("  -u          Display only undefined symbols\n", 2);
}

int options_parsing(char *arg)
{
	if (arg && arg[0] == '-')
	{
		if (arg[1] == 'p' && !arg[2])
		{
			p = true;
			r = false;
		}
		else if (arg[1] == 'g' && !arg[2])
			g = true;
		else if (arg[1] == 'r' && !arg[2])
		{
			if (p == false)
				r = true;
		}	
		else if (arg[1] == 'u' && !arg[2])
			u = true;
		else
		{
			if (arg[2])
				return(printhelp(arg[2]), -1);
			else 
				return(printhelp(arg[1]), -1);
		}
		return (1);
	}
	else
		return (0);
}

int main(int argc, char *argv[])
{
	int ret = 0;
	int opt_ret = 0;
	int opt_nbr = 0;
	g = false;
	p = false;
	r = false;
	u = false;
	for (int i = 0; i < argc; i++)
	{
		opt_ret = options_parsing(argv[i+1]);
		if (opt_ret == -1)
			return (1);
		else if (opt_ret == 1)
		{
			opt_nbr++;
			continue;
		}
		void *ptr = parsing_mmaping(argc, argv[i+1], opt_nbr);
		if (ptr == NULL)
		{
			if (argc - opt_nbr >= 2 && (argv[i+1] == NULL || ft_strncmp(argv[i+1], "", 1) == 0))
				continue;
			ret++;
			continue;
		}
		Elf64_Ehdr *e_head = (Elf64_Ehdr *)ptr;
		e_type = e_head->e_type;
		if (argc - opt_nbr >= 3)
			ft_printf("\n%s:\n", argv[i+1]);
		if (e_head->e_ident[EI_CLASS] == ELFCLASS32)
		{
			if (find_sym_str_tab_32(ptr) != 0)
				ret++;
		}
		else
		{
			if (find_sym_str_tab_64(ptr) != 0)
				ret++;
		}
	}
	return (ret);
}



/*
// -a • -g • -u • -r • -p

TODO
Parsing des args 
if -p autour des sorts
function sort classique et revert deteminer par un if -r


RELOU : 
-a
--debug-syms
Afficher tous les symboles, même ceux spécifiques au débogueur ; normalement, ceux-ci ne sont pas listés.


CA PASSE:
-g
--extern-only
N'afficher que les symboles externes.

-u
--undefined-only
N'afficher que les symboles non définis (ceux externes à chaque fichier objet).


EASY:
// apres le sort commencer a i == siplayable numer et i--;
-r
--reverse-sort
Renverser l'ordre de tri (numérique ou alphabétique) ; commencer par le dernier.

// desactiver le sort
-p
--no-sort
Ne pas trier les symboles, uniquement les afficher dans leur ordre de rencontre.

*/