import QtQuick
import QtTest
import Chrono.Quick

// The regional formats: a value of the user's own, the example, what is kept, and the computer's values again.
TestCase {
    id: test
    name: "Formats"
    when: windowShown
    visible: true
    width: 400
    height: 300
    readonly property var day: new Date(2026, 11, 5, 17, 8)
    function cleanup() { CFormats.restoreDefaults([0, 1, 2, 3, 4, 5, 6]); CFormats.save() }
    function test_theDate() {
        CFormats.setFollowsSystem(CFormats.Date, false)
        CFormats.setPart("dateOrder", CFormats.YearMonthDay)
        CFormats.setPart("dateSeparator", "/")
        compare(CFormats.date(day), "2026/12/05")
        CFormats.setPart("dateOrder", CFormats.CustomOrder)
        CFormats.setPart("dateFormat", "d mmm yy")
        compare(CFormats.date(day), "5 Dec 26")
        CProgram.language = "nl"
        CFormats.setPart("longDateFormat", "dddd d mmmm yyyy")
        compare(CFormats.longDate(day), "zaterdag 5 december 2026")
        CProgram.language = "en_US"
    }
    function test_timeAndNumbers() {
        CFormats.setFollowsSystem(CFormats.Time, false)
        CFormats.setPart("is24Hour", false)
        verify(CFormats.time(day).toLowerCase().includes("5:08"))
        CFormats.setPart("is24Hour", true)
        compare(CFormats.time(day), "17:08")
        CFormats.setFollowsSystem(CFormats.Numbers, false)
        CFormats.setPart("thousands", ".")
        CFormats.setPart("decimal", ",")
        compare(CFormats.number(1234567.891, 2), "1.234.567,89")
    }
    function test_whatIsKept() {
        CFormats.setFollowsSystem(CFormats.Time, false)
        CFormats.setPart("is24Hour", false)
        verify(CFormats.hasChanges)
        CFormats.revert()
        verify(!CFormats.hasChanges)
        verify(CFormats.followsSystem(CFormats.Time))
        CFormats.setFollowsSystem(CFormats.Time, false)
        CFormats.save()
        CFormats.revert()
        verify(!CFormats.followsSystem(CFormats.Time))
    }
}
