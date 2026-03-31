/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   function_handler.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maeglin <maeglin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 11:37:35 by maeglin           #+#    #+#             */
/*   Updated: 2025/09/11 11:37:38 by maeglin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/header.h"

int	is_bi_function(char **argv)
{
	if (!argv || !argv[0])
		return (0);
	if (!ft_strcmp(argv[0], "cd"))
		return (1);
	if (!ft_strcmp(argv[0], "echo"))
		return (1);
	if (!ft_strcmp(argv[0], "env"))
		return (1);
	if (!ft_strcmp(argv[0], "exit"))
		return (1);
	if (!ft_strcmp(argv[0], "export"))
		return (1);
	if (!ft_strcmp(argv[0], "pwd"))
		return (1);
	if (!ft_strcmp(argv[0], "unset"))
		return (1);
	return (0);
}

int	execute_builtin(char **argv, t_shell *shell)
{
	if (!argv || !argv[0])
		return (1);
	if (ft_strcmp(argv[0], "cd") == 0)
		return (bi_cd(argv, &shell->env));
	if (ft_strcmp(argv[0], "echo") == 0)
		return (bi_echo(argv, shell->env));
	if (ft_strcmp(argv[0], "env") == 0)
		return (bi_env(argv, shell->env));
	if (ft_strcmp(argv[0], "exit") == 0)
		return (bi_exit(argv, shell));
	if (ft_strcmp(argv[0], "export") == 0)
		return (bi_export(argv, &shell->env));
	if (ft_strcmp(argv[0], "pwd") == 0)
		return (bi_pwd(argv, shell->env));
	if (ft_strcmp(argv[0], "unset") == 0)
		return (bi_unset(argv, &shell->env));
	return (1);
}

// // int function_handler(char **input)
// // {
// //     if (!is_bi_function(input)) //check if input is a built-in function
// //         {
// //             exec_external();
// //             return (0);
// //         }
// //     if (!strncmp(input[0], "pwd", 3))
// //         bi_pwd(input[0]);
// //     else if (!strncmp(input[0], "cd", 2))
// //         bi_cd(input[1]);
// //     else if (!strncmp(input[0], "exit", 4))
// //         bi_exit();
// //     else if (!strncmp(input[0], "echo", 4))
// //         bi_echo(input);
// //     else if (!strncmp(input[0], "env", 3))
// //         bi_env(input);
// //     else if (!strncmp(input[0], "export", 6))
// //         bi_export(input);
// //     else if (!strncmp(input[0], "unset", 5))
// //         bi_unset(input);
// //     // else if (!strncmp(input, "cd", 2))
// //     //     bi_cd(&input[3]);
// //     // else if (!strncmp(input, "exit", 4))
// //     //     bi_exit();
// //     // else if (!strncmp(input, "cd", 2))
// //     //     bi_cd(&input[3]);
// //     // else if (!strncmp(input, "exit", 4))
// //     //     bi_exit();
// //     else
// //         return (0);
// //     return (1);
// // }

// enum function {
//     cd_num = 1,
//     echo_num,
//     env_num,
//     exit_num,
//     export_num,
//     pwd_num,
//     unset_num,
// };

// int is_bi_function(t_ast *input)
// {
//     if (!strncmp(input->argv[0], "cd", 3))     
	// bis zum '\0' vergleichen: Use 3 not 2
//         return (cd_num);
//     if (!strncmp(input->argv[0], "echo", 5))
//         return (echo_num);
//     if (!strncmp(input->argv[0], "env", 4))
//         return (env_num);
//     if (!strncmp(input->argv[0], "exit", 5))
//         return (exit_num);
//     if (!strncmp(input->argv[0], "export", 7))
//         return (export_num);
//     if (!strncmp(input->argv[0], "pwd", 4))
//         return pwd_num;
//     if (!strncmp(input->argv[0], "unset", 6))
//         return unset_num;
//     return 0;
// }

// int function_handler(t_ast *input, t_env *env_list)
// {
//     int function_num = is_bi_function(input);
//     // if (function_num == 0) // kein Builtin
//     // {
//     //     exec_external(input, env_list);
//     //     return 0;
//     // }

//     // Je nach Funktion aufrufen, passende Argumente übergeben
//     switch (function_num) {
//         case cd_num:
//             // cd erwartet args[1] als Pfad, env_list für Variablen
//             return bi_cd(input->argv[1], env_list);

//         case echo_num:
//             // echo bekommt argv+1 (nach "echo") und env_list
//             bi_echo(&input->argv[1], env_list);
//             break ;

//         case env_num:
//             // env gibt alle Variablen aus
//             bi_env(env_list);
//             break ;

//         case exit_num:
//             // exit ohne Argumente
//             bi_exit();
//             // normal endet hier das Programm, Return wird nicht erreicht
//             break ;

//         case export_num:
//             // export nimmt alle args nach argv[0]
//             return bi_export(&input->argv[1], &env_list);

//         case pwd_num:
//             bi_pwd();
//             return 0;

//         case unset_num:
//             // unset nimmt alle args nach argv[0]
//             return bi_unset(&input->argv[1], &env_list);

//         default:
//             return 0;
//     }

//     return 1;
// }

// // enum function {
// //   cd_num = 1,
// //   echo_num,
// //   env_num,
// //   exit_num,
// //   export_num,
// //   pwd_num,
// //   unset_num,
// // };

// // int is_bi_function(t_ast *input)
// // {
// //     if (!strncmp(input->argv[0], "cd", 2)) //string richtig vergleichen
// //         return cd_num;
// //     if (!strncmp(input->argv[0], "echo", 4))
// //         return echo_num;
// //     if (!strncmp(input->argv[0], "env", 3))
// //         return env_num;
// //     if (!strncmp(input->argv[0], "exit", 3))
// //         return exit_num;
// //     if (!strncmp(input->argv[0], "export", 6))
// //         return export_num;
// //     if (!strncmp(input->argv[0], "pwd", 3))
// //         return pwd_num;
// //     if (!strncmp(input->argv[0], "unset", 5))
// //         return unset_num;
// //     return 0;
// // }

// // int function_handler(t_ast *input, t_env *env)
// // {
// //     int function_num;

// //     function_num = is_bi_function;
// //     if (function_num == 0) //check if input is a built-in function
// //         {
// //             exec_external();
// //             return 0;
// //         }
// //     if (!strncmp(input->argv[0], "pwd", 3))
// //         bi_pwd(input->argv[0]);
// //     else if (!strncmp(input->argv[0], "cd", 2))
// //         bi_cd(input->argv[1], env);
// //     else if (!strncmp(input[0], "exit", 4))
// //         bi_exit();
// //     else if (!strncmp(input[0], "echo", 4))
// //         bi_echo(input);
// //     else if (!strncmp(input[0], "env", 3))
// //         bi_env(input);
// //     else if (!strncmp(input[0], "export", 6))
// //         bi_export(input);
// //     else if (!strncmp(input[0], "unset", 5))
// //         bi_unset(input);
// //     else if (!strncmp(input, "cd", 2))
// //         bi_cd(&input[3]);
// //     else if (!strncmp(input, "exit", 4))
// //         bi_exit();
// //     else if (!strncmp(input, "cd", 2))
// //         bi_cd(&input[3]);
// //     else if (!strncmp(input, "exit", 4))
// //         bi_exit();
// //     else
// //         return 0;
// //     return 1;
// // }
