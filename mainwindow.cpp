#include "mainwindow.h"

#include <QComboBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QResizeEvent>
#include <QSlider>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>
#include <QSizePolicy>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("Адаптивная анкета — QSizePolicy");
    resize(640, 520);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(18, 18, 18, 18);
    root->setSpacing(12);

    auto *title = new QLabel("Анкета покупателя", this);
    QFont f = title->font();
    f.setPointSize(16);
    f.setBold(true);
    title->setFont(f);
    root->addWidget(title);

    m_form = new QFormLayout;
    m_form->setContentsMargins(12, 12, 12, 12);
    m_form->setSpacing(10);

    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setPlaceholderText("Ваше имя");
    m_nameEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_emailEdit = new QLineEdit(this);
    m_emailEdit->setPlaceholderText("name@example.com");
    m_emailEdit->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    m_commentEdit = new QLineEdit(this);
    m_commentEdit->setPlaceholderText("Что добавить в список покупок?");
    m_commentEdit->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);

    m_form->addRow("Имя:", m_nameEdit);
    m_form->addRow("Электронная почта:", m_emailEdit);
    m_form->addRow("Комментарий:", m_commentEdit);
    root->addLayout(m_form);

    auto *settings = new QHBoxLayout;
    m_policyCombo = new QComboBox(this);
    m_policyCombo->addItems({"Expanding", "Preferred", "Minimum", "Fixed"});
    auto *policyButton = new QPushButton("Применить политику", this);
    settings->addWidget(new QLabel("Политика поля:", this));
    settings->addWidget(m_policyCombo, 1);
    settings->addWidget(policyButton);
    root->addLayout(settings);

    auto *spacingRow = new QHBoxLayout;
    m_spacingSlider = new QSlider(Qt::Horizontal, this);
    m_spacingSlider->setRange(4, 28);
    m_spacingSlider->setValue(10);
    spacingRow->addWidget(new QLabel("Зазор:", this));
    spacingRow->addWidget(m_spacingSlider, 1);
    root->addLayout(spacingRow);

    m_log = new QPlainTextEdit(this);
    m_log->setReadOnly(true);
    m_log->setPlaceholderText("Здесь отображаются размеры окна и параметры компоновки");
    root->addWidget(m_log, 1);

    connect(policyButton, &QPushButton::clicked, this, &MainWindow::applyPolicy);
    connect(m_spacingSlider, &QSlider::valueChanged, this, &MainWindow::applySpacing);
    applyPolicy();
    applySpacing(m_spacingSlider->value());
}

void MainWindow::applyPolicy()
{
    const auto value = m_policyCombo->currentText();
    QSizePolicy::Policy policy = QSizePolicy::Expanding;
    if (value == "Preferred") policy = QSizePolicy::Preferred;
    else if (value == "Minimum") policy = QSizePolicy::Minimum;
    else if (value == "Fixed") policy = QSizePolicy::Fixed;

    m_commentEdit->setSizePolicy(policy, QSizePolicy::Fixed);
    m_commentEdit->updateGeometry();
    m_log->appendPlainText("Политика поля комментария: " + value);
    qDebug() << "QSizePolicy:" << value;
}

void MainWindow::applySpacing()
{
    const int spacing = m_spacingSlider->value();
    m_form->setSpacing(spacing);
    m_form->setContentsMargins(spacing, spacing, spacing, spacing);
    m_log->appendPlainText(QString("Отступы и зазоры: %1 px").arg(spacing));
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    const QString line = QString("Размер окна: %1 x %2")
                             .arg(event->size().width()).arg(event->size().height());
    if (m_log) m_log->appendPlainText(line);
    qDebug() << line;
}
