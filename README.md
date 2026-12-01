\# Лабораторная работа №4. Размерные политики и адаптивные интерфейсы в Qt Widgets



\*\*Выполнил:\*\* <ФИО>, группа <группа>

\*\*Репозиторий:\*\* https://github.com/<логин>/adaptive-form



\## Цель работы

Изучить механизм QSizePolicy, управление свободным местом через addStretch(),

настройку setContentsMargins()/setSpacing() и построить адаптивную форму

на QFormLayout.



\## Описание приложения

AdaptiveForm - окно-анкета (имя, email, возраст, страна, описание, согласие).

\- «Описание» тянется по вертикали и забирает свободное место (Expanding).

\- «Возраст» фиксирован по ширине (Fixed) и обёрнут в QHBoxLayout с addStretch().

\- Кнопки ОК/Отмена прижаты вправо через addStretch().

\- Панель режимов позволяет на лету менять политики и отступы.

\- Поля логируют resizeEvent() в консоль.



\## Сборка и запуск

Требования: Qt 5/6 (модуль Widgets), qmake, компилятор с C++17.



```bash

qmake AdaptiveForm.pro

make        # или mingw32-make / nmake на Windows

./AdaptiveForm

```

Либо открыть `AdaptiveForm.pro` в Qt Creator и нажать Run.



\## Структура проекта

| Файл | Назначение |

|---|---|

| `AdaptiveForm.pro` | Файл проекта qmake |

| `main.cpp` | Точка входа |

| `adaptivefield.h/.cpp` | AdaptiveLineEdit, AdaptiveTextEdit (без Q\_OBJECT) |

| `formwindow.h/.cpp` | Главное окно (с Q\_OBJECT, слоты кнопок) |



\## Кнопки и режимы

| Кнопка | Действие |

|---|---|

| Компактный | margins=8, spacing=4 |

| Развёрнутый | margins=24, spacing=12 |

| Описание: тянуть/фикс. | Вертикальная политика описания Expanding <-> Fixed |

| Возраст: фикс./тянуть | Горизонтальная политика возраста Fixed <-> Expanding |

| Дамп политик | Выводит политики полей в qDebug |

| Дамп размеров | Выводит cur / sizeHint / minimumSizeHint |

| ОК / Отмена | Выводят данные/сообщение в лог и закрывают окно |



\## Ход выполнения

1\. Создан проект Qt Widgets Application (qmake), удалён .ui.

2\. Реализованы AdaptiveLineEdit / AdaptiveTextEdit с логом resizeEvent().

3\. Собрана форма на QFormLayout, добавлены три addStretch().

4\. Добавлены режимы отступов и переключатели политик.

5\. Добавлены дампы политик и размеров.

6\. Проведена проверка адаптивности растяжением окна.



\## Результаты



\### Окно программы

!\[Окно](screenshots/01\_window.png)



\### Лог при запуске

!\[Лог](screenshots/02\_log\_start.png)



```

<вставьте свой лог: \[CREATE], \[POLICY], \[MARGIN], \[INIT], \[RESIZE]>

```



Значения в `\[POLICY]`: Fixed = 0, Expanding = 7.



\### Растяжение по вертикали

!\[Resize](screenshots/03\_resize\_vertical.png)



При растяжении по вертикали растёт только «Описание» (Expanding),

остальные поля сохраняют высоту (Fixed).



\### Режим «Компактный»

!\[Компактный](screenshots/04\_compact.png)



\### Дампы политик и размеров

!\[Дампы](screenshots/05\_dumps.png)



```

<вставьте свой дамп>

```



\## Найденные особенности и ошибки

\- Метка «\&Возраст:» отображалась с амперсандом, так как поле лежит в

&#x20; QHBoxLayout и QFormLayout не назначает buddy автоматически. Исправлено

&#x20; созданием QLabel и вызовом setBuddy(\&m\_age).

\- Двойные отступы предотвращены обнулением margins у вложенного QFormLayout.

\- Без updateGeometry() после смены политики layout не пересчитывается сразу.



\## Ответы на контрольные вопросы

1\. \*\*Растяжение поля по ширине:\*\* задать горизонтальную политику Expanding

&#x20;  (`setSizePolicy(QSizePolicy::Expanding, ...)`).

2\. \*\*ОК/Отмена вправо:\*\* в QHBoxLayout сначала `addStretch()`, затем кнопки.

3\. \*\*Зазор между группами:\*\* растущий - `addStretch()` (или QSpacerItem с

&#x20;  Expanding); фиксированный - `addSpacing(px)`.

4\. \*\*Минимальный размер:\*\* `setMinimumSize()` (layout всегда уважает минимум

&#x20;  и minimumSizeHint()).

5\. \*\*Меньше отступы от краёв:\*\* `layout->setContentsMargins(l, t, r, b)`.

6\. \*\*Двойные отступы:\*\* обнулить margins у вложенного layout

&#x20;  (`setContentsMargins(0,0,0,0)`), оставив отступы только у внешнего.

7\. \*\*Форма «подпись: поле»:\*\* QFormLayout и `addRow(label, field)`.

8\. \*\*Короткое поле в форме:\*\* обернуть его в QHBoxLayout, добавить

&#x20;  `addStretch()` и вставить строку `addRow(label, layout)`.

9\. \*\*Смена политики на лету:\*\* `setSizePolicy()` и затем `updateGeometry()`.

10\. \*\*Рост многострочного поля по высоте:\*\* вертикальная политика Expanding

&#x20;   у QPlainTextEdit.

11\. \*\*Проверка роста в логе:\*\* переопределить `resizeEvent()` и выводить

&#x20;   `event->size()` через qDebug().

12\. \*\*Отладка вёрстки:\*\* дампы `sizePolicy()` и `width()/height()/sizeHint()/

&#x20;   minimumSizeHint()` по всем полям (кнопки «Дамп политик/размеров»).



\## Выводы

<2-4 предложения своими словами: что изучили, как layout распределяет место,

зачем нужны addStretch и updateGeometry, чем полезен лог resizeEvent>

