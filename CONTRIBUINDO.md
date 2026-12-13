# Contribuindo

- Compile com `build.bat`. `build.bat test` gera a versão que roda roteiros de
  teclas e salva capturas (`platform/testhooks.h`).
- Código novo vai em `platform/`. Mude `src/` o mínimo possível e marque a
  mudança com um comentário `// port:`.
- O jogo base fica fiel ao original: melhorias entram como opção desligável.
- Não envie saves nem arquivos extraídos do jogo.
- Tradução: copie `lang/pt-BR.txt` para `lang/<código>.txt` e peça a revisão de
  um falante nativo antes de enviar.
- Ao contribuir, você aceita que a sua parte saia sob a mesma licença
  ([LICENCA.md](LICENCA.md)).
