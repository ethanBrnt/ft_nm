/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eburnet <eburnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/12 11:51:06 by eburnet           #+#    #+#             */
/*   Updated: 2026/06/01 14:59:56 by eburnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_nm.h"
uint16_t e_type;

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

void *parsing_mmaping(int argc, char *filename)
{
	if (argc < 2)
		filename = "a.out";
	else if (argc >= 2)
	{
		if (filename == NULL || ft_strncmp(filename, "", 1) == 0)
			return (NULL);
		else
			filename = filename;
	}
	int fd_file = open(filename, O_RDONLY);
	if (fd_file < 0)
	{
		ft_putstr_fd("ft_nm: '", 2);
		ft_putstr_fd(filename, 2);
		perror("'");
		return (NULL);
	}
	fd_file = open(filename, O_RDONLY | __O_NOFOLLOW);
	if (fd_file < 0)
	{
		ft_putstr_fd("ft_nm: ", 2);
		ft_putstr_fd(filename, 2);
		ft_putstr_fd(": no symbols\n", 2);
		return (NULL);
	}
	struct stat fstat_res;
	fstat(fd_file, &fstat_res);
	if (!S_ISREG(fstat_res.st_mode) && !S_ISLNK(fstat_res.st_mode))
	{
		ft_putstr_fd("ft_nm: Warning: '", 2);
		ft_putstr_fd(filename, 2);
		ft_putstr_fd("' is a directory\n", 2);
		return (NULL);
	}
	int file_length = fstat_res.st_size;
	void *ptr = mmap(NULL, file_length, PROT_READ, MAP_PRIVATE, fd_file, 0);
	if (ptr == MAP_FAILED)
		return (ft_putstr_fd("ft_nm: mmap failed\n", 2), NULL);
	return (ptr);
}

int main(int argc, char *argv[])
{
	int ret = 0;
	for (int i = 0; i < argc - 1; i++)
	{
		void *ptr = parsing_mmaping(argc, argv[i+1]);
		if (ptr == NULL)
		{
			ret++;
			continue;
		}
		Elf64_Ehdr *e_head = (Elf64_Ehdr *)ptr;
		e_type = e_head->e_type;
		if (argc >= 3)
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