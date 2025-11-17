#pragma once
#include "pch.h"
#include "Savelev_Book.h"

class Textbook : public Book
{
private:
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

    virtual std::wstring GetSubject() { return Subject; }
    virtual int GetGradeLevel() { return GradeLevel; }

    virtual void SetSubject(std::wstring subject) { Subject = subject; }
    virtual void SetGradeLevel(int level) { GradeLevel = level; }

};

BOOST_CLASS_EXPORT_KEY(Textbook)

