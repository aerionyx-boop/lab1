package main

import (
	"encoding/json"
	"fmt"
	"os"
	"path/filepath"
)

type Database struct {
	Arrays       map[string]*MyArray
	ForwardLists map[string]*ForwardList
	DoublyLists  map[string]*DoublyList
	Stacks       map[string]*MyStack
	Queues       map[string]*MyQueue
	Trees        map[string]json.RawMessage
}

func NewDatabase() *Database {
	return &Database{
		Arrays:       make(map[string]*MyArray),
		ForwardLists: make(map[string]*ForwardList),
		DoublyLists:  make(map[string]*DoublyList),
		Stacks:       make(map[string]*MyStack),
		Queues:       make(map[string]*MyQueue),
		Trees:        make(map[string]json.RawMessage),
	}
}

func records[T interface{ GetData() []string }](containers map[string]T) map[string][]string {
	group := make(map[string][]string)
	for name, container := range containers {
		values := container.GetData()
		if values == nil {
			values = []string{}
		}
		group[name] = values
	}
	return group
}

func (db *Database) SaveToFile(filename string) error {
	data := map[string]any{
		"array": records(db.Arrays), "forward_list": records(db.ForwardLists),
		"doubly_list": records(db.DoublyLists), "stack": records(db.Stacks),
		"queue": records(db.Queues),
	}
	if len(db.Trees) > 0 {
		data["tree"] = db.Trees
	}

	raw, err := json.MarshalIndent(data, "", "    ")
	if err != nil {
		return err
	}
	file, err := os.CreateTemp(filepath.Dir(filename), ".lab1-json-*")
	if err != nil {
		return err
	}
	defer os.Remove(file.Name())
	_, writeErr := file.Write(append(raw, '\n'))
	closeErr := file.Close()
	if writeErr != nil {
		return writeErr
	}
	if closeErr != nil {
		return closeErr
	}
	return os.Rename(file.Name(), filename)
}

func (db *Database) LoadFromFile(filename string) error {
	raw, err := os.ReadFile(filename)
	if os.IsNotExist(err) {
		return nil
	}
	if err != nil {
		return err
	}

	var data map[string]map[string]json.RawMessage
	if err := json.Unmarshal(raw, &data); err != nil {
		return err
	}
	if data == nil {
		return fmt.Errorf("invalid JSON database")
	}

	legacyGroups := map[string]string{
		"M": "array", "F": "forward_list", "L": "doubly_list",
		"S": "stack", "Q": "queue", "T": "tree",
	}
	for group, containers := range data {
		var oldType string
		if kind, ok := containers["type"]; ok && json.Unmarshal(kind, &oldType) == nil && oldType != "" {
			values, ok := containers["values"]
			if !ok {
				return fmt.Errorf("missing values for %q", group)
			}
			if err := db.loadValues(legacyGroups[oldType], group, values); err != nil {
				return err
			}
			continue
		}
		for name, values := range containers {
			if err := db.loadValues(group, name, values); err != nil {
				return err
			}
		}
	}
	return nil
}

func (db *Database) loadValues(group, name string, raw json.RawMessage) error {
	if group == "tree" {
		db.Trees[name] = raw
		return nil
	}

	var values []string
	if err := json.Unmarshal(raw, &values); err != nil {
		return err
	}
	switch group {
	case "array":
		container := &MyArray{}
		container.SetData(values)
		db.Arrays[name] = container
	case "forward_list":
		container := &ForwardList{}
		container.SetData(values)
		db.ForwardLists[name] = container
	case "doubly_list":
		container := &DoublyList{}
		container.SetData(values)
		db.DoublyLists[name] = container
	case "stack":
		container := &MyStack{}
		container.SetData(values)
		db.Stacks[name] = container
	case "queue":
		container := &MyQueue{}
		container.SetData(values)
		db.Queues[name] = container
	default:
		return fmt.Errorf("unknown container type for %q", name)
	}
	return nil
}
