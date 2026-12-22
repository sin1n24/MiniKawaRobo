// 検索結果に別の言語のページを混ぜない (日本語ページでは日本語版だけ、英語ページでは /en/ だけ)
          if ((docs[i].relUrl.indexOf('/en/') === 0) !== (document.documentElement.lang === 'en')) continue;
