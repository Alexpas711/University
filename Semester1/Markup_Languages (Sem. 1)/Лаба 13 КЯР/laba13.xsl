<?xml version="1.0" encoding="UTF-8"?>
<xsl:stylesheet version="1.0"
      xmlns:xsl="http://www.w3.org/1999/XSL/Transform">

  <xsl:output method="html" encoding="UTF-8" indent="yes"/>


  <xsl:template match="/catalog">
    <html>
    <head>
      <title>Каталог товаров</title>

    </head>

    <body>
      <h1><xsl:value-of select="hhh"/></h1>

      <table border="1" cellpadding="8" cellspacing="0">
        <tr bgcolor="#e0e0e0">
          <th>Название</th>
          <th>Описание</th>
          <th>Цена</th>
        </tr>

        <xsl:for-each select="productik">
          <xsl:sort select="number(bun)" data-type="number" order="ascending"/>

          <tr>
            <td><xsl:value-of select="pro"/></td>
            <td><xsl:value-of select="text"/></td>
            <td><xsl:value-of select="bun"/></td>
          </tr>
        </xsl:for-each>

      </table>
    </body>
    </html>
  </xsl:template>

</xsl:stylesheet>
