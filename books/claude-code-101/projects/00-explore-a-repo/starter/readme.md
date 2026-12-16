# wordcount

Counts the words in text files or standard input and prints them, most
frequent first.

    go run . notes.txt draft.txt
    cat notes.txt | go run . -top 5

A word is a run of letters, digits and apostrophes. Case is ignored.

Run the tests with `go test ./...`.
