#include "patient_queue.h"

#include <QtWidgets/QAbstractItemView>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

class MediQueueWindow : public QWidget
{
public:
    MediQueueWindow()
    {
        setWindowTitle("MediQueue");
        resize(720, 480);

        createUi();
        updateTable();
    }

private:
    QLineEdit *nameInput;
    QLineEdit *searchInput;
    QSpinBox *ageInput;
    QComboBox *problemInput;
    QTableWidget *patientTable;
    QLabel *statusLabel;

    PatientQueue hospitalQueue;

    void createUi()
    {
        auto *layout = new QVBoxLayout(this);

        auto *title = new QLabel("MediQueue - Hospital Queue");
        title->setStyleSheet("font-size: 22px; font-weight: bold;");

        nameInput = new QLineEdit;
        nameInput->setPlaceholderText("Patient name");

        ageInput = new QSpinBox;
        ageInput->setRange(1, 120);
        ageInput->setValue(25);

        problemInput = new QComboBox;
        problemInput->setEditable(true);
        problemInput->addItems({"heart attack", "stroke", "accident", "fracture", "burn",
                                "infection", "fever", "headache", "cold", "checkup"});

        searchInput = new QLineEdit;
        searchInput->setPlaceholderText("Patient name to search");

        auto *formLayout = new QFormLayout;
        formLayout->addRow("Name:", nameInput);
        formLayout->addRow("Age:", ageInput);
        formLayout->addRow("Problem:", problemInput);
        formLayout->addRow("Search:", searchInput);

        auto *addButton = new QPushButton("Add Patient");
        auto *serveButton = new QPushButton("Serve Next Patient");
        auto *removeButton = new QPushButton("Remove Selected Patient");
        auto *searchButton = new QPushButton("Search Patient");
        auto *showAllButton = new QPushButton("Show All Patients");

        patientTable = new QTableWidget(0, 5);
        patientTable->setHorizontalHeaderLabels({"Name", "Age", "Problem", "Priority", "Arrival"});
        patientTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        patientTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        patientTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        patientTable->setSelectionMode(QAbstractItemView::SingleSelection);

        statusLabel = new QLabel("Ready");

        layout->addWidget(title);
        layout->addLayout(formLayout);
        layout->addWidget(addButton);
        layout->addWidget(serveButton);
        layout->addWidget(removeButton);
        layout->addWidget(searchButton);
        layout->addWidget(showAllButton);
        layout->addWidget(patientTable);
        layout->addWidget(statusLabel);

        connect(addButton, &QPushButton::clicked, this, [this]() {
            addPatient();
        });

        connect(serveButton, &QPushButton::clicked, this, [this]() {
            servePatient();
        });

        connect(removeButton, &QPushButton::clicked, this, [this]() {
            removeSelectedPatient();
        });

        connect(searchButton, &QPushButton::clicked, this, [this]() {
            searchPatient();
        });

        connect(showAllButton, &QPushButton::clicked, this, [this]() {
            searchInput->clear();
            updateTable();
            statusLabel->setText("Showing all patients");
        });
    }

    void addPatient()
    {
        QString name = nameInput->text().trimmed();
        QString problem = problemInput->currentText().trimmed();

        if (name.isEmpty() || problem.isEmpty())
        {
            QMessageBox::warning(this, "Input Error", "Please enter name and problem.");
            return;
        }

        Patient patient = hospitalQueue.addPatient(name.toStdString(),
                                                   ageInput->value(),
                                                   problem.toStdString());

        nameInput->clear();
        updateTable();
        statusLabel->setText("Patient added: " + QString::fromStdString(patient.name));
    }

    void servePatient()
    {
        Patient patient;
        if (!hospitalQueue.servePatient(patient))
        {
            QMessageBox::information(this, "Queue Empty", "No patients are waiting.");
            return;
        }

        updateTable();

        QMessageBox::information(this, "Serving Patient",
                                 "Now serving: " + QString::fromStdString(patient.name) +
                                     "\nProblem: " + QString::fromStdString(patient.problem) +
                                     "\nPriority: " + QString::number(patient.priority));

        statusLabel->setText("Served: " + QString::fromStdString(patient.name));
    }

    void removeSelectedPatient()
    {
        int row = patientTable->currentRow();
        if (row < 0)
        {
            QMessageBox::information(this, "No Selection", "Please select a patient from the table.");
            return;
        }

        int arrivalOrder = patientTable->item(row, 4)->text().toInt();
        hospitalQueue.removeByArrivalOrder(arrivalOrder);
        updateTable();

        statusLabel->setText("Selected patient removed");
    }

    void searchPatient()
    {
        QString name = searchInput->text().trimmed();
        if (name.isEmpty())
        {
            updateTable();
            statusLabel->setText("Enter a name to search");
            return;
        }

        updateTable(hospitalQueue.searchByName(name.toStdString()));
        statusLabel->setText("Search results for: " + name);
    }

    void updateTable()
    {
        updateTable(hospitalQueue.getPatientsInPriorityOrder());
    }

    void updateTable(const std::vector<Patient> &patients)
    {
        patientTable->setRowCount(0);

        for (const Patient &patient : patients)
        {
            int row = patientTable->rowCount();
            patientTable->insertRow(row);

            addCell(row, 0, QString::fromStdString(patient.name));
            addCell(row, 1, QString::number(patient.age));
            addCell(row, 2, QString::fromStdString(patient.problem));
            addCell(row, 3, QString::number(patient.priority));
            addCell(row, 4, QString::number(patient.arrivalOrder));
        }
    }

    void addCell(int row, int column, const QString &text)
    {
        patientTable->setItem(row, column, new QTableWidgetItem(text));
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MediQueueWindow window;
    window.show();

    return app.exec();
}
