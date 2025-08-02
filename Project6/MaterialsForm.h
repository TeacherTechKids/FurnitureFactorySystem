#pragma once

#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

#include "ArchiveForm.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

public ref class MaterialsForm : public Form
{
public:
    MaterialsForm(ArchiveForm^ archiveForm)
    {
        this->archive = archiveForm;
        InitializeComponent();
    }

protected:
    ~MaterialsForm()
    {
    }

private:
    Label^ lblSupplier;
    TextBox^ txtSupplier;
    Label^ lblMaterial;
    TextBox^ txtMaterial;
    Label^ lblUnit;
    TextBox^ txtUnit;
    Label^ lblQuantity;
    NumericUpDown^ numQuantity;
    Label^ lblDate;
    DateTimePicker^ dtpDate;
    Button^ btnSubmit;

    ArchiveForm^ archive;

    void InitializeComponent()
    {
        // Форма
        this->Text = "Заказ материалов";
        this->Size = Drawing::Size(400, 350);
        this->StartPosition = FormStartPosition::CenterScreen;
        this->BackColor = Color::WhiteSmoke;

        // Поставщик
        lblSupplier = gcnew Label();
        lblSupplier->Text = "Поставщик:";
        lblSupplier->Location = Point(20, 20);
        lblSupplier->AutoSize = true;
        this->Controls->Add(lblSupplier);

        txtSupplier = gcnew TextBox();
        txtSupplier->Location = Point(120, 18);
        txtSupplier->Width = 240;
        this->Controls->Add(txtSupplier);

        // Материал
        lblMaterial = gcnew Label();
        lblMaterial->Text = "Материал:";
        lblMaterial->Location = Point(20, 60);
        lblMaterial->AutoSize = true;
        this->Controls->Add(lblMaterial);

        txtMaterial = gcnew TextBox();
        txtMaterial->Location = Point(120, 58);
        txtMaterial->Width = 240;
        this->Controls->Add(txtMaterial);

        // Единица
        lblUnit = gcnew Label();
        lblUnit->Text = "Ед. изм.:";
        lblUnit->Location = Point(20, 100);
        lblUnit->AutoSize = true;
        this->Controls->Add(lblUnit);

        txtUnit = gcnew TextBox();
        txtUnit->Location = Point(120, 98);
        txtUnit->Width = 100;
        this->Controls->Add(txtUnit);

        // Количество
        lblQuantity = gcnew Label();
        lblQuantity->Text = "Количество:";
        lblQuantity->Location = Point(20, 140);
        lblQuantity->AutoSize = true;
        this->Controls->Add(lblQuantity);

        numQuantity = gcnew NumericUpDown();
        numQuantity->Location = Point(120, 138);
        numQuantity->Width = 100;
        numQuantity->Minimum = 1;
        numQuantity->Maximum = 10000;
        this->Controls->Add(numQuantity);

        // Дата
        lblDate = gcnew Label();
        lblDate->Text = "Дата заказа:";
        lblDate->Location = Point(20, 180);
        lblDate->AutoSize = true;
        this->Controls->Add(lblDate);

        dtpDate = gcnew DateTimePicker();
        dtpDate->Format = DateTimePickerFormat::Short;
        dtpDate->Location = Point(120, 178);
        dtpDate->Width = 120;
        this->Controls->Add(dtpDate);

        // Кнопка Оформить
        btnSubmit = gcnew Button();
        btnSubmit->Text = "Оформить";
        btnSubmit->Size = Drawing::Size(340, 40);
        btnSubmit->Location = Point(20, 230);
        btnSubmit->BackColor = Color::LightSeaGreen;
        btnSubmit->ForeColor = Color::White;
        btnSubmit->Click += gcnew EventHandler(this, &MaterialsForm::OnSubmit);
        this->Controls->Add(btnSubmit);
    }

    void OnSubmit(Object^, EventArgs^)
    {
        // Сборка строки
        String^ entry = String::Format(
            "Поставщик: {0}; Материал: {1}; Ед.: {2}; Кол-во: {3}; Дата: {4}",
            txtSupplier->Text->Trim(),
            txtMaterial->Text->Trim(),
            txtUnit->Text->Trim(),
            numQuantity->Value,
            dtpDate->Value.ToShortDateString()
        );

        // Проверка
        if (String::IsNullOrWhiteSpace(txtSupplier->Text) ||
            String::IsNullOrWhiteSpace(txtMaterial->Text) ||
            String::IsNullOrWhiteSpace(txtUnit->Text))
        {
            MessageBox::Show("Пожалуйста, заполните все поля.", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            return;
        }

        // Отправка в архив
        archive->AddOrderToArchive(entry);
        MessageBox::Show("Заказ материалов отправлен в архив.", "Успех", MessageBoxButtons::OK, MessageBoxIcon::Information);
        this->Close();
    }
};
