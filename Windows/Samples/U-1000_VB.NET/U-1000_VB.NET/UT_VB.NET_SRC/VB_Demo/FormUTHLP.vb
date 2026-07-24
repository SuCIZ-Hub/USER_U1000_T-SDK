Imports System.Windows.Forms
Imports System.IO


Public Class FormUTHLP
    Public strFileName As String
    Private temp As String
    Private Sub OK_Button_Click(ByVal sender As System.Object, ByVal e As System.EventArgs)
        Me.DialogResult = System.Windows.Forms.DialogResult.OK
        Me.Close()
    End Sub

    Private Sub Cancel_Button_Click(ByVal sender As System.Object, ByVal e As System.EventArgs)
        Me.DialogResult = System.Windows.Forms.DialogResult.Cancel
        Me.Close()
    End Sub

    Private Sub Button1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Button1.Click
        Me.Close()
    End Sub

    Private Sub FormUTHLP_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load
        Dim tmp As String
        Dim r As StreamReader
        TextBox1.Text = ""

        r = New StreamReader(strFileName, System.Text.Encoding.GetEncoding("GB2312"))

        Do While Not r.EndOfStream
            tmp = r.ReadLine
            tmp += vbCrLf
            TextBox1.Text += tmp
        Loop
        r.Close()

    End Sub
End Class
