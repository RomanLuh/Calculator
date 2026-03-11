#ifndef CALCULATORWINDOW_H
#define CALCULATORWINDOW_H
#include <QObject>
#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QString>

class CalculatorWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit CalculatorWindow(QWidget *parent = nullptr);

signals:

private slots:
    void onButtonClicked();

private:
    //view
    QWidget* m_central = nullptr;
    QVBoxLayout * m_rootlayout = nullptr;
    QLabel* m_display = nullptr;
    QGridLayout* m_keybord = nullptr;

    QPushButton* makeButton(QString name, QString objName);

    double m_acc = 0.0;
    QString m_pendigOp;
    bool m_waitingForNewNumber= true;
    bool m_error = false;

    double currentValue()const;
    void setDisplayNumber(double v);
    void clearAll();
    void applyPendingOperation(double rhs);
    void inputDigit(const QString& d);
    void inputDot();
    void inputOp(const QString& op);
    void inputEquals();
    void inputBackspace();
};

#endif // CALCULATORWINDOW_H
