<?xml version="1.0" encoding="UTF-8"?>
<xsl:stylesheet version="1.0"
    xmlns:xsl="http://www.w3.org/1999/XSL/Transform">

    <xsl:output method="html" encoding="UTF-8" indent="yes"/>

    <xsl:template match="/attestation">
        <html>
        <head>
            <title>Аттестация студентов</title>
            <style>
                table {
                    border-collapse: collapse;
                    width: 60%;
                    font-family: Arial, sans-serif;
                }
                th, td {
                    padding: 8px;
                    border: 1px solid #555;
                    text-align: center;
                }
                .low { background-color: #ff9999; }     
                .high { background-color: #99ff99; }    
            </style>
        </head>
        <body>
            <h2>Результаты аттестации студентов</h2>

            <table>
                <tr>
                    <th>Студент</th>
                    <th>Предмет</th>
                    <th>Оценка</th>
                </tr>

                <xsl:for-each select="student">
                    <tr>
                        <td><xsl:value-of select="name"/></td>
                        <td><xsl:value-of select="subject"/></td>

                        <td>
                            <xsl:attribute name="class">
                                <xsl:choose>
                                    <xsl:when test="grade &lt; 4">low</xsl:when>
                                    <xsl:when test="grade &gt; 8">high</xsl:when>
                                </xsl:choose>
                            </xsl:attribute>

                            <xsl:value-of select="grade"/>
                        </td>
                    </tr>
                </xsl:for-each>
            </table>
        </body>
        </html>
    </xsl:template>

</xsl:stylesheet>
