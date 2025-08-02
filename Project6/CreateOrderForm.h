#pragma once

#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

#include "ArchiveForm.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Collections::Generic;

public ref class CreateOrderForm : public Form
{
public:
    CreateOrderForm(ArchiveForm^ archiveForm)
    {
        this->archive = archiveForm;
        InitializeComponent();
    }

protected:
    ~CreateOrderForm()
    {
    }

private:
    Panel^ headerPanel;
    Button^ addFieldBtn;
    Label^ headerLabel;
    Label^ instructionLabel;
    FlowLayoutPanel^ fieldsPanel;
    Button^ submitBtn;
    List<TextBox^>^ textFields;
    ArchiveForm^ archive;

    void InitializeComponent()
    {
        // Настройка формы
        this->Text = "Создание заказа";
        this->Size = Drawing::Size(500, 500);
        this->StartPosition = FormStartPosition::CenterScreen;
        this->BackColor = Color::White;

        // Список полей
        textFields = gcnew List<TextBox^>();

        // Верхняя панель
        headerPanel = gcnew Panel();
        headerPanel->Dock = DockStyle::Top;
        headerPanel->Height = 50;
        headerPanel->BackColor = Color::LightGray;

        addFieldBtn = gcnew Button();
        addFieldBtn->Text = "+";
        addFieldBtn->Size = Drawing::Size(40, 40);
        addFieldBtn->Location = Point(10, 5);
        addFieldBtn->Click += gcnew EventHandler(this, &CreateOrderForm::OnAddField);
        headerPanel->Controls->Add(addFieldBtn);

        headerLabel = gcnew Label();
        headerLabel->Text = "Создать заказ";
        headerLabel->AutoSize = true;
        headerLabel->Location = Point(60, 15);
        headerPanel->Controls->Add(headerLabel);

        this->Controls->Add(headerPanel);

        // Инструкция
        instructionLabel = gcnew Label();
        instructionLabel->Text = "Оформить заказ";
        instructionLabel->ForeColor = Color::DimGray;
        instructionLabel->AutoSize = true;
        instructionLabel->Location = Point(20, 70);
        this->Controls->Add(instructionLabel);

        // Панель для полей
        fieldsPanel = gcnew FlowLayoutPanel();
        fieldsPanel->Location = Point(20, 100);
        fieldsPanel->Size = Drawing::Size(460, 300);
        fieldsPanel->FlowDirection = FlowDirection::TopDown;
        fieldsPanel->WrapContents = false;
        fieldsPanel->AutoScroll = true;
        // Убираем padding у панели
        fieldsPanel->Padding = System::Windows::Forms::Padding(0);
        this->Controls->Add(fieldsPanel);

        // Кнопка Оформить
        submitBtn = gcnew Button();
        submitBtn->Text = "Оформить заказ";
        submitBtn->Dock = DockStyle::Bottom;
        submitBtn->Height = 50;
        submitBtn->BackColor = Color::LightGreen;
        submitBtn->Click += gcnew EventHandler(this, &CreateOrderForm::OnSubmit);
        this->Controls->Add(submitBtn);
    }

    void OnAddField(Object^ sender, EventArgs^ e)
    {
        if (instructionLabel->Visible)
            instructionLabel->Visible = false;

        TextBox^ tb = gcnew TextBox();
        tb->Width = 440;
        tb->Margin = System::Windows::Forms::Padding(0, 5, 0, 5);
        textFields->Add(tb);
        fieldsPanel->Controls->Add(tb);
    }

    void OnSubmit(Object^ sender, EventArgs^ e)
    {
        StringBuilder^ sb = gcnew StringBuilder();
        for each (TextBox ^ tb in textFields)
        {
            if (!String::IsNullOrWhiteSpace(tb->Text))
                sb->AppendLine(tb->Text->Trim());
        }
        String^ data = sb->ToString()->Trim();
        if (!String::IsNullOrEmpty(data))
        {
            if (archive != nullptr)
                archive->AddOrderToArchive(data);
            MessageBox::Show("Заказ оформлен и отправлен в архив.", "Успех", MessageBoxButtons::OK, MessageBoxIcon::Information);
            this->Close();
        }
        else
        {
            MessageBox::Show("Добавьте хотя бы одно поле заказа.", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }
    }
};
