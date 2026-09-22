/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:15:59 by flaltens          #+#    #+#             */
/*   Updated: 2025/10/10 15:27:27 by flaltens         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>
# include <stdint.h>

int	ft_write_char(char c);
int	ft_printf(const char *str, ...);
int	ft_print_str(char *str);
int	ft_print_int(int i);
int	ft_print_ui(unsigned int i);
int	ft_print_hex(unsigned int i, int c);
int	ft_print_ptr(uintptr_t adr);

#endif
