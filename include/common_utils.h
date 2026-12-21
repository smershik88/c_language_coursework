#ifndef COMMON_UTILS_H
#define COMMON_UTILS_H

// Макрос для преобразования значения x в строку "x"
#define STR_HELPER(x) #x
// Макрос-обертка над макросом STR_HELPER(x) для корректного раскрытия аргумета x
#define STR(x) STR_HELPER(x)

#endif
