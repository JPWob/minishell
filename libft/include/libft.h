/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/11 13:50:10 by maeglin           #+#    #+#             */
/*   Updated: 2025/09/11 13:52:46 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H

# include <aio.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdarg.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
# define MAX_FD 64000

typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}	t_list;

// Part 1
int			ft_isalpha(int x);
int			ft_isdigit(int x);
int			ft_isalnum(int x);
int			ft_isascii(int x);
int			ft_isprint(int x);
size_t		ft_strlen(const char *str);
void		*ft_memset(void *s, int c, size_t n);
void		ft_bzero(void *s, size_t n);
void		*ft_memcpy(void *dest_str, const void *src_str, size_t n);
void		*ft_memmove(void *dest, const void *src, size_t n);
size_t		ft_strlcpy(char *dest, const char *src, size_t size);
size_t		ft_strlcat(char *dest, const char *src, size_t size); //wip
int			ft_toupper(int x);
int			ft_tolower(int x);
char		*ft_strchr(const char *s, int c); //wip
char		*ft_strrchr(const char *s, int c); //wip
int			ft_strncmp(const char *s1, const char *s2, size_t n);
int			ft_strcmp(const char *s1, const char *s2);
void		*ft_memchr(const void *s, int c, size_t n);
int			ft_memcmp(const void *s1, const void *s2, size_t n);
char		*ft_strnstr(const char *big, const char *little, size_t len);
int			ft_atoi(const char *str);

// Part 2
void		*ft_calloc(size_t nmemb, size_t size);
char		*ft_strdup(const char *s);
char		*ft_substr(char const *s, unsigned int start, size_t len);
char		*ft_strjoin(char const *s1, char const *s2);
char		*ft_strtrim(char const *s1, char const *set);
char		**ft_split(char const *s, char c);
char		*ft_itoa(int n);
char		*ft_strmapi(char const *s, char (*f)(unsigned int, char));
void		ft_striteri(char *s, void (*f)(unsigned int, char*));
void		ft_putchar_fd(char c, int fd);
void		ft_putstr_fd(char *s, int fd);
void		ft_putendl_fd(char *s, int fd);
void		ft_putnbr_fd(int n, int fd);

// Bonus
t_list		*ft_lstnew(void *content);
void		ft_lstadd_front(t_list **lst, t_list *new);
int			ft_lstsize(t_list *lst);
t_list		*ft_lstlast(t_list *lst);
void		ft_lstadd_back(t_list **lst, t_list *new);
void		ft_lstdelone(t_list *lst, void (*del)(void*));
void		ft_lstclear(t_list **lst, void (*del)(void*));
void		ft_lstiter(t_list *lst, void (*f)(void *));
t_list		*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *));

// printf
int			ft_printf(const char *input, ...);
int			pf_putchar(char c);
int			pf_putstr(char *str);
int			pf_putnbr_uint(unsigned int n);
int			pf_putnbr_int(int n);
int			pf_putnbr_hex(size_t n, char x);
int			pf_print_address(void *ptr);

// fprintf
int			ft_fprintf(int fd, const char *input, ...);
int			pf_putchar_fd(int fd, char c);
int			pf_putstr_fd(int fd, char *str);
int			pf_putnbr_uint_fd(int fd, unsigned int n);
int			pf_putnbr_int_fd(int fd, int n);
int			pf_putnbr_hex_fd(int fd, size_t n, char x);
int			pf_print_address_fd(int fd, void *ptr);

// get next line
char		*get_next_line(int fd);

//later added
char		*ft_strndup(const char *s, size_t n);
char		*ft_strcpy(char *dst, const char *src);

#endif // LIBFT_H
