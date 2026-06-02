/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_nm.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eburnet <eburnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/18 15:39:13 by eburnet           #+#    #+#             */
/*   Updated: 2026/06/02 12:11:01 by eburnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft/libft.h"
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <string.h>
#include <errno.h>
#include <stdio.h>
#include <elf.h>
#include <stdbool.h>
#include <unistd.h>
#include <stdlib.h>

extern uint16_t e_type;
extern bool g;
extern bool p;
extern bool r;
extern bool u;

void quick_sort_32(Elf32_Sym *sym_table, int *sym_tab_index, int start, int end, char *str_table);
void quick_sort_64(Elf64_Sym *sym_table, int *sym_tab_index, int start, int end, char *str_table);
char find_sym_type_64(Elf64_Sym sym_tab_elem, Elf64_Shdr *s_head_first);
char find_sym_type_32(Elf32_Sym sym_tab_elem, Elf32_Shdr *s_head_first);
char *padding_management(int st_value, char type, bool is_32);
void *parsing_mmaping(int argc, char *filename, int opt_nbr);
int find_sym_str_tab_64(void *ptr);
int find_sym_str_tab_32(void *ptr);
int sort_data_32(void *ptr_e_stroff, int symbol_nbr, void *ptr_e_symoff, Elf32_Shdr *s_head_first);
int sort_data_64(void *ptr_e_stroff, int symbol_nbr, void *ptr_e_symoff, Elf64_Shdr *s_head_first);
void stable_fix_64(Elf64_Sym *sym_table, int *sym_tab_index, int printable_sym_nbr, char *str_table);
void stable_fix_32(Elf32_Sym *sym_table, int *sym_tab_index, int printable_sym_nbr, char *str_table);
int	ft_strcmp(const char *s1, const char *s2);
int ft_strcmp_skip_special_char(char *s1, char *s2);
void	swap(int *a, int *b);