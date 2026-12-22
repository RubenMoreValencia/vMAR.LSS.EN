# Run in vMAR.LSS.EN after building build-h10.
stopifnot(file.exists("reference/oracle.R"))
source("reference/oracle.R", encoding = "UTF-8")
read_tsv <- function(path) read.delim(path, sep = "\t", quote = "", comment.char = "",
  colClasses = "character", na.strings = NULL, encoding = "UTF-8", check.names = FALSE)
entries <- read_tsv("reference/entries.tsv")
cues <- read_tsv("reference/cues.tsv")
cases <- read_tsv("tests/pilot.tsv")
stopifnot(file.exists("build-h10/lss_en_eval"), file.exists("build-h10/lss_es_eval"))
for (lang in c("en", "es")) {
  cli <- paste0("./build-h10/lss_", lang, "_eval")
  perfil <- system2(cli, "--profile", stdout = TRUE)
  stopifnot(length(perfil) == 1L, strsplit(perfil, "\t", fixed = TRUE)[[1]][1] == lang)
}
resultados <- list()
for (i in seq_len(nrow(cases))) {
  row <- cases[i, ]
  ref <- pilot_reference(row$source, row$question, row$lang, entries, cues)
  cli <- paste0("./build-h10/lss_", row$lang, "_eval")
  out <- system2(cli, c("--eval", shQuote(row$source), shQuote(row$question)), stdout = TRUE)
  if (!is.null(attr(out, "status"))) stop("Fallo del ejecutable en ", row$id)
  parts <- strsplit(out, "\t", fixed = TRUE)[[1]]
  stopifnot(length(parts) == 3L, parts[1] == ref$intent, parts[2] == ref$relations,
    as.integer(parts[3]) == ref$unresolved, parts[1] == row$intent,
    parts[2] == row$relations, as.integer(parts[3]) == as.integer(row$unresolved))
  resultados[[row$id]] <- parts
  cat(row$id, "| referencia R–C y anotación PASS\n")
}
pares <- read_tsv("tests/pairs.tsv")
for (i in seq_len(nrow(pares))) {
  stopifnot(identical(resultados[[pares$en[i]]], resultados[[pares$es[i]]]))
}
cat("Pares EN–ES PASS:", nrow(pares), "\n")
cat("LSS-H10 R–C multilingue PASS:", nrow(cases), "casos piloto\n")
