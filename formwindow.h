#ifndef FORMWINDOW_H
#define FORMWINDOW_H

#include <QWidget>
#include <QList>
#include "adaptivefield.h"

class QFormLayout;
class QVBoxLayout;
class QHBoxLayout;
class QLabel;
class QComboBox;
class QCheckBox;
class QPushButton;

class FormWindow : public QWidget
{
    Q_OBJECT // нужен: есть слоты кнопок (в отличие от adaptivefield)

public:
    explicit FormWindow(QWidget *parent = nullptr);
    ~FormWindow() override;

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void setCompactMode();           // уменьшить margins/spacing
    void setComfortableMode();       // увеличить margins/spacing
    void toggleDescriptionPolicy();  // описание: Expanding <-> Fixed (верт.)
    void toggleAgePolicy();          // возраст: Fixed <-> Expanding (гориз.)
    void dumpSizePolicies();         // политики всех отслеживаемых полей
    void dumpSizes();                // size/sizeHint/min всех полей
    void onAccept();                 // кнопка ОК
    void onReject();                 // кнопка Отмена

private:
    void setupUi();
    static QString policyName(QSizePolicy::Policy p); // флаг -> имя строкой

    // Поля формы
    AdaptiveLineEdit m_name;
    AdaptiveLineEdit m_email;
    AdaptiveLineEdit m_age;
    QComboBox *m_country;
    AdaptiveTextEdit m_description;
    QCheckBox *m_agree;

    // Layout
    QVBoxLayout *m_rootLayout;   // основной вертикальный
    QFormLayout *m_formLayout;   // анкета «метка: поле»

    // Список виджетов для дампа
    QList<QWidget*> m_trackedFields;

    // Состояние переключателей
    bool m_descriptionExpanding;
    bool m_ageExpanding;
};

#endif // FORMWINDOW_H