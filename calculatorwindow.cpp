#include "calculatorwindow.h"

CalculatorWindow::CalculatorWindow(QWidget *parent)
    : QMainWindow{parent}
{
    m_central = new QWidget(this);
    setCentralWidget(m_central);

    m_rootlayout = new QVBoxLayout(m_central);
    m_rootlayout->setContentsMargins(12,12,12,12);
    m_rootlayout->setSpacing(10);

    m_display = new QLabel("0",m_central);
    m_display->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_display->setMinimumHeight(70);
    QFont font= m_display->font();
    font.setPointSize(18);
    m_display->setFont(font);

    m_rootlayout->addWidget(m_display);

    //buttons
    m_keybord = new QGridLayout();
    m_keybord->setSpacing(8);

    m_rootlayout->addLayout(m_keybord);

    int number = 1;
    for(int row = 2; row >= 0; --row){
        for(int colum = 0; colum < 3; ++colum ){
            const int digit = number++;
            const QString obj = QString::number(digit);
            QPushButton *button = makeButton(obj,obj);

            button->setMinimumSize(60,55);
            m_keybord->addWidget(button,row+1,colum);
        }
    }

    QPushButton * button0 = makeButton("0","0");
    m_keybord->addWidget(button0,4,0,1,2);

    QPushButton * dot = makeButton(".", ".");
    m_keybord->addWidget(dot,4,2);

    const QStringList ops = {"/","*","-","+","="};
    for(int i =0; i<ops.size();++i){
        const QString op = ops[i];
        QPushButton * button = makeButton(op,op);
        button->setMinimumSize(60,55);
        m_keybord->addWidget(button,i,3);
    }

    QPushButton * clear = makeButton("C", "cmd_clear");
    QPushButton * back = makeButton("<-","cmd_back");
    QPushButton * sign = makeButton("±", "cmd_sign");

    m_keybord->addWidget(clear,0,0);
    m_keybord->addWidget(back,0,1);
    m_keybord->addWidget(sign,0,2);
}

 QPushButton* CalculatorWindow::makeButton(QString name, QString objName)
{
    QPushButton* b= new QPushButton(name,m_central);
    b->setObjectName(objName);
    connect(b,&QPushButton::clicked,this, &CalculatorWindow::onButtonClicked);
    b->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);

    return b;
}

double CalculatorWindow::currentValue()const
{
    bool ok = false;
    const double v = m_display->text().toDouble(&ok);
    return ok ? v : 0.0;
}

void CalculatorWindow::setDisplayNumber(double v)
{
    if(qFuzzyCompare(v+1.0,1.0))v=0.0;
    m_display->setText(QString::number(v,'g',15));
}

void CalculatorWindow::clearAll()
{
    m_acc = 0.0;
    m_pendigOp.clear();
    m_waitingForNewNumber = true;
    m_error = false;
    m_display->setText("0");
}

void CalculatorWindow::applyPendingOperation(double rhs)
{
    if(m_pendigOp.isEmpty()){
        m_acc=rhs;
        return;
    }

    if(m_pendigOp=="+")m_acc = m_acc+rhs;
    else if(m_pendigOp=="-")m_acc = m_acc-rhs;
    else if(m_pendigOp=="*")m_acc = m_acc*rhs;
    else if(m_pendigOp=="/"){
        if(qFuzzyIsNull(rhs)){
            m_error= true;
            m_display->setText("Error::division by zero");
            return;
        }
        m_acc = m_acc/rhs;
    }
}

void CalculatorWindow::inputDigit(const QString& d)
{
    if(m_error)clearAll();
    if(m_waitingForNewNumber){
        m_display->setText(d);
        m_waitingForNewNumber= false;
        return;
    }
    if(m_display->text()=="0")
        m_display->setText(d);
    else{
        m_display->setText(m_display->text()+d);
    }
}

void CalculatorWindow::inputDot()
{
    if(m_error)clearAll();
    if(m_display->text()=="0"){
        m_display->setText("0.");
    }
    QString t = m_display->text();
    if(!t.contains("."))
        m_display->setText(t+".");
}

void CalculatorWindow::inputBackspace()
{
    if(m_error){clearAll(); return;}

    if(m_waitingForNewNumber) return;

    QString t = m_display->text();
    if(!t.isEmpty()) t.chop(1);
    if(t.isEmpty()||t== "-")
        t="0";
    m_display->setText(t);
}

void CalculatorWindow::inputOp(const QString& op)
{
    if(m_error)return;

    if(m_waitingForNewNumber){
        m_pendigOp=op;
        return;
    }

    const double rhs = currentValue();

    if(m_pendigOp.isEmpty()){
        m_acc=rhs;
    }else{
        applyPendingOperation(rhs);
        if(m_error) return;
    }

    setDisplayNumber(m_acc);

    m_pendigOp = op;
    m_waitingForNewNumber = true;
}

void CalculatorWindow::inputEquals(){
    if(m_error)return;

    if(m_pendigOp.isEmpty())return;

    const double rhs = currentValue();
    applyPendingOperation(rhs);
    if(m_error)return;

    setDisplayNumber(m_acc);

    m_pendigOp.clear();
    m_waitingForNewNumber= true;
}

void CalculatorWindow::onButtonClicked()
{
    auto* b = qobject_cast<QPushButton*>(sender());

    const QString key = b->objectName();
    if(key.size() == 1 && key[0].isDigit()){
        inputDigit(key);
        return;
    }

    if(key == "cmd_clear"){
        clearAll();
        return;
    }

    if(key == "cmd_back"){
        inputBackspace();
        return;
    }

    if(key == "."){
        inputDot();
        return;
    }

    if(key=="+" || key=="-" || key=="*" || key=="/"){
        inputOp(key);
        return;
    }

    if(key=="="){
        inputEquals();
        return;
    }

    if(key=="sign"){
        if(m_error)return;
        if(m_waitingForNewNumber)return;

        double v = currentValue();
        v=-v;
        setDisplayNumber(v);
        return;
    }
}


















