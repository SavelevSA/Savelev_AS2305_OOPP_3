// savelev_textbook.h
#pragma once
#include "pch.h"
#include "Savelev_Book.h"

class Textbook : public Book
{
private:
    friend class AddEditDialog;
    friend class boost::serialization::access;

    template<class Archive>
    void serialize(Archive& ar, const unsigned int version)
    {
        ar& boost::serialization::base_object<Book>(*this);
        ar& Subject;
        ar& GradeLevel;
    }

    std::wstring Subject;
    int GradeLevel;

public:
    Textbook();
    ~Textbook() override;

    QStringList getParameters() override;

    // Переопределенные методы для работы с диалогом
    //void fillDialogFields(AddEditDialog* dialog) override;
    void updateFromDialog(AddEditDialog* dialog) override;
    bool validateDialogData(AddEditDialog* dialog) override;

    void Setter(std::wstring subject, int grade);
    void Setter(std::wstring name, std::wstring author, int pages, bool status,
                std::wstring subject, int grade);

    virtual std::wstring GetSubject() override { return Subject; }
    virtual int GetGradeLevel() override { return GradeLevel; }

    virtual void SetSubject(std::wstring subject) override { Subject = subject; }
    virtual void SetGradeLevel(int level) override { GradeLevel = level; }


    template<typename DialogType>
    void fillDialogFields(DialogType* dialog) const
    {
        Book::fillDialogFields(dialog);
        auto ui = dialog->ui;
        ui->comboBox->setCurrentIndex(1);
        ui->SubjectEdit->setText(QString::fromStdWString(Subject));
        ui->GradeBox->setValue(GradeLevel);
    }

};


BOOST_CLASS_EXPORT_KEY(Textbook)
