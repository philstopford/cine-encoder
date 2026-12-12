/***********************************************************************

                          C I N E   E N C O D E R
                                JULY, 2020
                            COPYRIGHT (C) 2020

 FILE: test_helper.cpp
 COMMENT: Unit tests for Helper utility functions
 LICENSE: GNU General Public License v3.0

***********************************************************************/

#include <QtTest>
#include "helper.h"

class TestHelper : public QObject
{
    Q_OBJECT

private slots:
    void testMakeFileStringFFMPEGFilterReady_singleQuote();
    void testMakeFileStringFFMPEGFilterReady_pathWithSingleQuote();
    void testMakeFileStringFFMPEGFilterReady_unicodeSingleQuotes();
    void testMakeFileStringFFMPEGFilterReady_colon();
    void testMakeFileStringFFMPEGFilterReady_backslash();
    void testMakeFileStringFFMPEGFilterReady_space();
    void testMakeFileStringFFMPEGFilterReady_brackets();
    void testMakeFileStringFFMPEGFilterReady_complex();
    void testMakeFileStringFFMPEGReady_noEscaping();
    void testReorderPreservesFileRecords();
    void testUniqueFilePath_preservesDotsInDirectory();
};

void TestHelper::testMakeFileStringFFMPEGFilterReady_singleQuote()
{
    // Test filename with single quote for filter usage
    QString input1 = "Don't.mkv";  // ASCII apostrophe
    QString result1 = Helper::makeFileStringFFMPEGFilterReady(input1);
    QString expected1 = R"(filename=Don\\\'t.mkv)";
    QCOMPARE(result1, expected1);
}

void TestHelper::testMakeFileStringFFMPEGFilterReady_pathWithSingleQuote()
{
    QString input = "/home/phil/Downloads/X-Men '97 (2024)/X-Men '97 - S01E05.mkv";
    QString result = Helper::makeFileStringFFMPEGFilterReady(input);

    QString expected = R"(filename=/home/phil/Downloads/X-Men \\\'97 (2024)/X-Men \\\'97 - S01E05.mkv)";
    QCOMPARE(result, expected);
}

void TestHelper::testMakeFileStringFFMPEGFilterReady_unicodeSingleQuotes()
{
    // Unicode quote-like characters are valid filename characters, not FFmpeg quotes.
    QString input2 = QString("Don%1t.mkv").arg(QChar(0x2019));
    QString result2 = Helper::makeFileStringFFMPEGFilterReady(input2);
    QString expected2 = "filename=" + input2;
    QCOMPARE(result2, expected2);
}

void TestHelper::testMakeFileStringFFMPEGFilterReady_colon()
{
    // Test filename with colon for filter usage
    QString input = "Test:File.mkv";
    QString result = Helper::makeFileStringFFMPEGFilterReady(input);
    
    QString expected = R"(filename=Test\\:File.mkv)";
    QCOMPARE(result, expected);
}

void TestHelper::testMakeFileStringFFMPEGFilterReady_backslash()
{
    // Test filename with backslash for filter usage
    QString input = "Test\\File.mkv";
    QString result = Helper::makeFileStringFFMPEGFilterReady(input);
    
    QString expected = R"(filename=Test\\\\File.mkv)";
    QCOMPARE(result, expected);
}

void TestHelper::testMakeFileStringFFMPEGFilterReady_space()
{
    // Test filename with space for filter usage
    QString input = "Test File.mkv";
    QString result = Helper::makeFileStringFFMPEGFilterReady(input);
    
    QString expected = "filename=Test File.mkv";
    QCOMPARE(result, expected);
}

void TestHelper::testMakeFileStringFFMPEGFilterReady_brackets()
{
    // Test filename with brackets for filter usage
    QString input = "Test[1].mkv";
    QString result = Helper::makeFileStringFFMPEGFilterReady(input);
    
    QString expected = R"(filename=Test\[1\].mkv)";
    QCOMPARE(result, expected);
}

void TestHelper::testMakeFileStringFFMPEGFilterReady_complex()
{
    // Test filename with multiple special characters for filter usage
    QString input = "Don't Test [2023].mkv";
    QString result = Helper::makeFileStringFFMPEGFilterReady(input);
    
    QString expected = R"(filename=Don\\\'t Test \[2023\].mkv)";
    QCOMPARE(result, expected);
}

void TestHelper::testMakeFileStringFFMPEGReady_noEscaping()
{
    // Test that makeFileStringFFMPEGReady doesn't escape (used for file paths with QProcess)
    QString input = "Don't Test [2023].mkv";
    QString result = Helper::makeFileStringFFMPEGReady(input);
    
    // Should return the string as-is since QProcess handles escaping
    QCOMPARE(result, input);
}

void TestHelper::testReorderPreservesFileRecords()
{
    QVector<QString> files{"A-one-track", "B-two-tracks", "C-one-track"};
    Helper::reorder(files, QVector<int>{2, 0, 1});
    QCOMPARE(files, (QVector<QString>{"C-one-track", "A-one-track", "B-two-tracks"}));

    Helper::reorder(files, QVector<int>{2, 1, 0});
    QCOMPARE(files, (QVector<QString>{"B-two-tracks", "A-one-track", "C-one-track"}));
}

void TestHelper::testUniqueFilePath_preservesDotsInDirectory()
{
    QTemporaryDir root;
    QVERIFY(root.isValid());
    const QString dirPath = root.path()
        + "/Dr. Strangelove (1964) Criterion (2160p UHD Bluray x265 10bit DV HDR FLAC 1.0 r00t)";
    QVERIFY(QDir().mkpath(dirPath));

    const QString target = dirPath + "/Dr. Strangelove (1964).mkv";

    // Free path is returned unchanged.
    QCOMPARE(Helper::uniqueFilePath(target), target);

    // Existing file: only the file name gets a suffix.
    QFile existing(target);
    QVERIFY(existing.open(QIODevice::WriteOnly));
    existing.close();
    QCOMPARE(Helper::uniqueFilePath(target), dirPath + "/Dr. Strangelove (1964)_0.mkv");

    QFile existing0(dirPath + "/Dr. Strangelove (1964)_0.mkv");
    QVERIFY(existing0.open(QIODevice::WriteOnly));
    existing0.close();
    QCOMPARE(Helper::uniqueFilePath(target), dirPath + "/Dr. Strangelove (1964)_1.mkv");
}

QTEST_MAIN(TestHelper)
#include "test_helper.moc"
