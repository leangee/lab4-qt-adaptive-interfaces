#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>

class QComboBox;
class QFormLayout;
class QLineEdit;
class QLabel;
class QPlainTextEdit;
class QSlider;

class MainWindow : public QWidget
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void applyPolicy();
    void applySpacing();

private:
    QLineEdit *m_nameEdit;
    QLineEdit *m_emailEdit;
    QLineEdit *m_commentEdit;
    QComboBox *m_policyCombo;
    QSlider *m_spacingSlider;
    QPlainTextEdit *m_log;
    QFormLayout *m_form;
};

#endif
