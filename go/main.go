package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	filename := "data.json"
	query := ""

	args := os.Args[1:]
	for i := 0; i < len(args); i++ {
		switch args[i] {
		case "--file":
			if i+1 < len(args) {
				filename = args[i+1]
				i++
			}
		case "--query":
			if i+1 < len(args) {
				query = args[i+1]
				i++
			}
		}
	}

	db := NewDatabase()
	if err := db.LoadFromFile(filename); err != nil {
		fmt.Fprintln(os.Stderr, "Error loading:", err)
		os.Exit(1)
	}

	if query == "" {
		return
	}

	tokens := strings.Fields(query)
	if len(tokens) < 2 {
		fmt.Fprintln(os.Stderr, "Error: container name required")
		os.Exit(1)
	}

	cmd := tokens[0]
	name := tokens[1]
	val := ""
	if len(tokens) > 2 {
		val = tokens[2]
	}

	defer func() {
		if r := recover(); r != nil {
			fmt.Fprintln(os.Stderr, "Error:", r)
			os.Exit(1)
		}
	}()

	atoi := func(s string) int {
		v, err := strconv.Atoi(s)
		if err != nil {
			panic("expected integer")
		}
		return v
	}

	getOrCreateA := func(m map[string]*MyArray, n string) *MyArray {
		if _, ok := m[n]; !ok {
			m[n] = &MyArray{}
		}
		return m[n]
	}
	getOrCreateF := func(m map[string]*ForwardList, n string) *ForwardList {
		if _, ok := m[n]; !ok {
			m[n] = &ForwardList{}
		}
		return m[n]
	}
	getOrCreateD := func(m map[string]*DoublyList, n string) *DoublyList {
		if _, ok := m[n]; !ok {
			m[n] = &DoublyList{}
		}
		return m[n]
	}
	getOrCreateS := func(m map[string]*MyStack, n string) *MyStack {
		if _, ok := m[n]; !ok {
			m[n] = &MyStack{}
		}
		return m[n]
	}
	getOrCreateQ := func(m map[string]*MyQueue, n string) *MyQueue {
		if _, ok := m[n]; !ok {
			m[n] = &MyQueue{}
		}
		return m[n]
	}

	must := func(err error) {
		if err != nil {
			panic(err)
		}
	}
	saveAndSay := func(msg string) {
		must(db.SaveToFile(filename))
		fmt.Println(msg)
	}

	switch cmd {
	case "PRINT":
		found := false
		if v, ok := db.Arrays[name]; ok {
			fmt.Print(name, ": ")
			v.Print()
			fmt.Println()
			found = true
		}
		if v, ok := db.ForwardLists[name]; ok {
			fmt.Print(name, ": ")
			v.Print()
			fmt.Println()
			found = true
		}
		if v, ok := db.DoublyLists[name]; ok {
			fmt.Print(name, ": ")
			v.Print()
			fmt.Println()
			found = true
		}
		if v, ok := db.Stacks[name]; ok {
			fmt.Print(name, ": ")
			v.Print()
			fmt.Println()
			found = true
		}
		if v, ok := db.Queues[name]; ok {
			fmt.Print(name, ": ")
			v.Print()
			fmt.Println()
			found = true
		}
		if !found {
			fmt.Fprintf(os.Stderr, "Error: Container '%s' not found\n", name)
		}

	case "MPUSH":
		getOrCreateA(db.Arrays, name).PushBack(val)
		saveAndSay("MPUSH ok")
	case "MINSERT":
		must(getOrCreateA(db.Arrays, name).InsertAt(atoi(val), tokens[3]))
		saveAndSay("MINSERT ok")
	case "MGET":
		v, err := getOrCreateA(db.Arrays, name).Get(atoi(val))
		must(err)
		fmt.Println(v)
	case "MUPDATE":
		must(getOrCreateA(db.Arrays, name).UpdateAt(atoi(val), tokens[3]))
		saveAndSay("MUPDATE ok")
	case "MDEL_AT":
		must(getOrCreateA(db.Arrays, name).RemoveAt(atoi(val)))
		saveAndSay("MDEL_AT ok")
	case "MDEL_VALUE":
		getOrCreateA(db.Arrays, name).RemoveByValue(val)
		saveAndSay("MDEL_VALUE ok")
	case "MLEN":
		fmt.Println(getOrCreateA(db.Arrays, name).Length())

	case "FPUSH_FRONT":
		getOrCreateF(db.ForwardLists, name).PushFront(val)
		saveAndSay("FPUSH_FRONT ok")
	case "FPUSH_BACK":
		getOrCreateF(db.ForwardLists, name).PushBack(val)
		saveAndSay("FPUSH_BACK ok")
	case "FINSERT_BEFORE_AT", "FINSERT_AFTER_AT":
		list := db.ForwardLists[name]
		if list == nil || len(tokens) != 4 {
			panic("invalid insertion")
		}
		must(list.InsertAt(atoi(val), cmd == "FINSERT_AFTER_AT", tokens[3]))
		saveAndSay(cmd + " ok")
	case "FDEL_AT":
		must(getOrCreateF(db.ForwardLists, name).RemoveAt(atoi(val)))
		saveAndSay(cmd + " ok")
	case "FINSERT_BEFORE_VAL":
		getOrCreateF(db.ForwardLists, name).InsertBeforeValue(val, tokens[3])
		saveAndSay("FINSERT_BEFORE_VAL ok")
	case "FINSERT_AFTER_VAL":
		getOrCreateF(db.ForwardLists, name).InsertAfterValue(val, tokens[3])
		saveAndSay("FINSERT_AFTER_VAL ok")
	case "FPOP_FRONT":
		getOrCreateF(db.ForwardLists, name).PopFront()
		saveAndSay("FPOP_FRONT ok")
	case "FPOP_BACK":
		getOrCreateF(db.ForwardLists, name).PopBack()
		saveAndSay("FPOP_BACK ok")
	case "FDEL_VALUE":
		getOrCreateF(db.ForwardLists, name).RemoveByValue(val)
		saveAndSay("FDEL_VALUE ok")
	case "FDEL_ALL":
		getOrCreateF(db.ForwardLists, name).RemoveAllByValue(val)
		saveAndSay("FDEL_ALL ok")
	case "FDEL_BEFORE":
		getOrCreateF(db.ForwardLists, name).RemoveBeforeValue(val)
		saveAndSay("FDEL_BEFORE ok")
	case "FDEL_AFTER":
		getOrCreateF(db.ForwardLists, name).RemoveAfterValue(val)
		saveAndSay("FDEL_AFTER ok")
	case "FGET":
		fmt.Println(getOrCreateF(db.ForwardLists, name).Find(val))

	case "LPUSH_FRONT":
		getOrCreateD(db.DoublyLists, name).PushFront(val)
		saveAndSay("LPUSH_FRONT ok")
	case "LPUSH_BACK":
		getOrCreateD(db.DoublyLists, name).PushBack(val)
		saveAndSay("LPUSH_BACK ok")
	case "LINSERT_BEFORE_AT", "LINSERT_AFTER_AT":
		list := db.DoublyLists[name]
		if list == nil || len(tokens) != 4 {
			panic("invalid insertion")
		}
		must(list.InsertAt(atoi(val), cmd == "LINSERT_AFTER_AT", tokens[3]))
		saveAndSay(cmd + " ok")
	case "LDEL_AT":
		must(getOrCreateD(db.DoublyLists, name).RemoveAt(atoi(val)))
		saveAndSay(cmd + " ok")
	case "LINSERT_BEFORE_VAL":
		getOrCreateD(db.DoublyLists, name).InsertBeforeValue(val, tokens[3])
		saveAndSay("LINSERT_BEFORE_VAL ok")
	case "LINSERT_AFTER_VAL":
		getOrCreateD(db.DoublyLists, name).InsertAfterValue(val, tokens[3])
		saveAndSay("LINSERT_AFTER_VAL ok")
	case "LPOP_FRONT":
		getOrCreateD(db.DoublyLists, name).PopFront()
		saveAndSay("LPOP_FRONT ok")
	case "LPOP_BACK":
		getOrCreateD(db.DoublyLists, name).PopBack()
		saveAndSay("LPOP_BACK ok")
	case "LDEL_VALUE":
		getOrCreateD(db.DoublyLists, name).RemoveByValue(val)
		saveAndSay("LDEL_VALUE ok")
	case "LDEL_ALL":
		getOrCreateD(db.DoublyLists, name).RemoveAllByValue(val)
		saveAndSay("LDEL_ALL ok")
	case "LDEL_BEFORE":
		getOrCreateD(db.DoublyLists, name).RemoveBeforeValue(val)
		saveAndSay("LDEL_BEFORE ok")
	case "LDEL_AFTER":
		getOrCreateD(db.DoublyLists, name).RemoveAfterValue(val)
		saveAndSay("LDEL_AFTER ok")
	case "LGET":
		fmt.Println(getOrCreateD(db.DoublyLists, name).Find(val))

	case "SPUSH":
		getOrCreateS(db.Stacks, name).Push(val)
		saveAndSay("SPUSH ok")
	case "SPOP":
		v, err := getOrCreateS(db.Stacks, name).Pop()
		must(err)
		fmt.Println(v)
		must(db.SaveToFile(filename))

	case "QPUSH":
		getOrCreateQ(db.Queues, name).Push(val)
		saveAndSay("QPUSH ok")
	case "QPOP":
		v, err := getOrCreateQ(db.Queues, name).Pop()
		must(err)
		fmt.Println(v)
		must(db.SaveToFile(filename))

	default:
		panic("unknown command: " + cmd)
	}
}
