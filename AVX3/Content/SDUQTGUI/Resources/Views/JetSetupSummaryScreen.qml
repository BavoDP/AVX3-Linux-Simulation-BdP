import QtQuick 2.5
import "../CustomStyles"
import "../Components"

Rectangle
{
    id: rootID
    property QtObject jetSetupSummaryViewModel

    anchors.fill: parent
    color: Colours.hjBlue

    TitleText
    {
        id: titleID
        text: "Summary"
    }

   Table
   {
        id: summaryID
        readonly property int bodyFontSize: 13

        anchors.top: titleID.bottom
        anchors.topMargin: 5
        anchors.left: rootID.left
        anchors.leftMargin: 35

        viewModel: jetSetupSummaryViewModel

        itemHeight: 65
        titleWidth: 0
        itemWidth: 300
        titleTextList: []

        delegate: Column
        {
            id: textListItemID
            width: summaryID.itemWidth

            Grid
            {
                id: endStopsID
                horizontalItemAlignment: Grid.AlignHCenter
                columnSpacing: 4
                columns: 4

                StandardText
                {
                    // PENDING BstJ:(WLF:) This 'Axis Count' thing only works 'cos Boost Jets have Steering but no Reverse, and "Steering" is first in the list...
                    // If we ever need to support Jets with Reverse but no Steering this will need considerable re-factoring... So let's hope we never do...
                    text: (index === 0 ) ? "Steering" : "Reverse"
                    font.pointSize: summaryID.bodyFontSize
                }

                StandardText
                {
                    text: "Low"
                    font.pointSize: summaryID.bodyFontSize
                    width: 70
                }

                StandardText
                {
                    text: "Mid"
                    font.pointSize: summaryID.bodyFontSize
                    width: 70
                }

                StandardText
                {
                    text: "High"
                    font.pointSize: summaryID.bodyFontSize
                    width: 70
                }

                StandardText
                {
                    text: "N0"
                    font.pointSize: summaryID.bodyFontSize
                }

                StandardText
                {
                    text: isNaN(jetSetupSummaryViewModel.low0[index])
                            ? "-"
                            :jetSetupSummaryViewModel.low0[index].toFixed(2)
                    font.pointSize: summaryID.bodyFontSize
                }

                StandardText
                {
                    text: isNaN(jetSetupSummaryViewModel.mid0[index])
                            ? "-"
                            :jetSetupSummaryViewModel.mid0[index].toFixed(2)
                    font.pointSize: summaryID.bodyFontSize
                }

                StandardText
                {
                    text: isNaN(jetSetupSummaryViewModel.high0[index])
                            ? "-"
                            :jetSetupSummaryViewModel.high0[index].toFixed(2)
                    font.pointSize: summaryID.bodyFontSize
                }

                StandardText
                {
                    text: "N1"
                    font.pointSize: summaryID.bodyFontSize
                }

                StandardText
                {
                    text: isNaN(jetSetupSummaryViewModel.low1[index])
                            ? "-"
                            :jetSetupSummaryViewModel.low1[index].toFixed(2)
                    font.pointSize: summaryID.bodyFontSize
                }

                StandardText
                {
                    text: isNaN(jetSetupSummaryViewModel.mid1[index])
                            ? "-"
                            :jetSetupSummaryViewModel.mid1[index].toFixed(2)
                    font.pointSize: summaryID.bodyFontSize
                }

                StandardText
                {
                    text: isNaN(jetSetupSummaryViewModel.high1[index])
                            ? "-"
                            :jetSetupSummaryViewModel.high1[index].toFixed(2)
                    font.pointSize: summaryID.bodyFontSize
                }
            }

            Grid
            {
                id: iDeadbandID
                horizontalItemAlignment: Grid.AlignLeft
                columnSpacing: 4
                columns: 2

                StandardText
                {
                    text: "Deadband Plus"
                    font.pointSize: summaryID.bodyFontSize
                }

                StandardText
                {
                    text: ( isNaN(jetSetupSummaryViewModel.deadbandPlus[index])
                            ? "-"
                            :jetSetupSummaryViewModel.deadbandPlus[index].toFixed(3) ) + "A"
                    font.pointSize: summaryID.bodyFontSize
                }

                StandardText
                {
                    text: "Deadband Minus"
                    font.pointSize: summaryID.bodyFontSize
                }

                StandardText
                {
                    text: ( isNaN(jetSetupSummaryViewModel.deadbandMinus[index])
                            ? "-"
                            :jetSetupSummaryViewModel.deadbandMinus[index].toFixed(3) ) + "A"
                    font.pointSize: summaryID.bodyFontSize
                }
            }
        }
   }

}
