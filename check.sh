#!/bin/bash

# Добавить элементы
echo 10 > /sys/kernel/kernel_stack/push
echo 20 > /sys/kernel/kernel_stack/push
echo 30 > /sys/kernel/kernel_stack/push
# Проверить размер
cat /sys/kernel/kernel_stack/size
# Вывод: 3
# Получить вершину без удаления
cat /sys/kernel/kernel_stack/peek
# Вывод: 30
# Удалить и получить элемент
cat /sys/kernel/kernel_stack/pop
# Вывод: 30
# Проверить новый размер
cat /sys/kernel/kernel_stack/size
# Вывод: 2
# Проверить пустоту
cat /sys/kernel/kernel_stack/is_empty
# Вывод: 0
# Очистить стек
echo 1 > /sys/kernel/kernel_stack/clear
# Вывод: 1
cat /sys/kernel/kernel_stack/is_empty
