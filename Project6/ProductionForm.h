#pragma once

#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

#include "ArchiveForm.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

public ref class ProductionForm : public Form
{
public:
    ProductionForm(ArchiveForm^ archiveForm)
    {
        this->archive = archiveForm;
        InitializeComponent();
    }

protected:
    ~ProductionForm() {}

private:
    Label^ lblOrderName;
    TextBox^ txtOrderName;
    Label^ lblQuantity;
    NumericUpDown^ numQuantity;
    Label^ lblStartDate;
    DateTimePicker^ dtpStartDate;
    Button^ btnStart;
    Button^ btnBack;

    ArchiveForm^ archive;

    void InitializeComponent()
    {
        // Форма
        this->Text = "Производство";
        this->Size = Drawing::Size(400, 300);
        this->StartPosition = FormStartPosition::CenterScreen;
        this->BackColor = Color::WhiteSmoke;

        // Название заказа
        lblOrderName = gcnew Label();
        lblOrderName->Text = "Номер/Имя заказа:";
        lblOrderName->Location = Point(20, 20);
        lblOrderName->AutoSize = true;
        this->Controls->Add(lblOrderName);

        txtOrderName = gcnew TextBox();
        txtOrderName->Location = Point(150, 18);
        txtOrderName->Width = 200;
        this->Controls->Add(txtOrderName);

        // Количество
        lblQuantity = gcnew Label();
        lblQuantity->Text = "Количество:";
        lblQuantity->Location = Point(20, 60);
        lblQuantity->AutoSize = true;
        this->Controls->Add(lblQuantity);

        numQuantity = gcnew NumericUpDown();
        numQuantity->Location = Point(150, 58);
        numQuantity->Width = 100;
        numQuantity->Minimum = 1;
        numQuantity->Maximum = 1000;
        this->Controls->Add(numQuantity);

        // Дата начала
        lblStartDate = gcnew Label();
        lblStartDate->Text = "Дата начала:";
        lblStartDate->Location = Point(20, 100);
        lblStartDate->AutoSize = true;
        this->Controls->Add(lblStartDate);

        dtpStartDate = gcnew DateTimePicker();
        dtpStartDate->Format = DateTimePickerFormat::Short;
        dtpStartDate->Location = Point(150, 98);
        dtpStartDate->Width = 120;
        this->Controls->Add(dtpStartDate);

        // Кнопка Начать производство
        btnStart = gcnew Button();
        btnStart->Text = "Начать производство";
        btnStart->Size = Drawing::Size(330, 40);
        btnStart->Location = Point(20, 150);
        btnStart->BackColor = Color::LightSteelBlue;
        btnStart->ForeColor = Color::Black;
        btnStart->Click += gcnew EventHandler(this, &ProductionForm::OnStart);
        this->Controls->Add(btnStart);

        // Кнопка Назад
        btnBack = gcnew Button();
        btnBack->Text = "Назад";
        btnBack->Size = Drawing::Size(330, 30);
        btnBack->Location = Point(20, 200);
        btnBack->BackColor = Color::LightGray;
        btnBack->Click += gcnew EventHandler(this, &ProductionForm::OnBack);
        this->Controls->Add(btnBack);
    }

    void OnStart(Object^, EventArgs^)
    {
        if (String::IsNullOrWhiteSpace(txtOrderName->Text))
        {
            MessageBox::Show("Введите номер или имя заказа.", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        // Подтверждение
        auto result = MessageBox::Show(
            "Вы действительно хотите начать производство заказа \"" + txtOrderName->Text + "\"?",
            "Подтверждение",
            MessageBoxButtons::YesNo,
            MessageBoxIcon::Question
        );

        if (result == ::DialogResult::Yes)
        {
            // Формируем строку для архива
            String^ entry = String::Format(
                "Производство заказа: {0}; Кол-во: {1}; Дата начала: {2}",
                txtOrderName->Text->Trim(),
                numQuantity->Value,
                dtpStartDate->Value.ToShortDateString()
            );

            // Отправка в архив
            archive->AddOrderToArchive(entry);

            MessageBox::Show("Производство запущено и добавлено в архив.", "Успех", MessageBoxButtons::OK, MessageBoxIcon::Information);
            this->Close();
        }
    }

    void OnBack(Object^, EventArgs^)
    {
        this->Close();
    }
};
