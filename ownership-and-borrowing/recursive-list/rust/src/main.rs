use std::ptr;

// The pointer refers to a node; it does not own it or keep it alive.
struct RawNode {
    value: i32,
    next: *const RawNode,
}

fn raw_pointer_list() {
    let second = RawNode {
        value: 2,
        next: ptr::null(),
    };
    let first = RawNode {
        value: 1,
        next: &second,
    };
    let mut current: *const RawNode = &first;

    print!("Raw pointers (local nodes):");
    while !current.is_null() {
        // SAFETY: Both local nodes are alive and unmoved throughout traversal.
        // Each non-null pointer refers to one of those nodes.
        let node = unsafe { &*current };
        print!(" {}", node.value);
        current = node.next;
    }
    println!();
}

// Each Box owns the next node; None marks the end of the list.
struct OwnedNode {
    value: i32,
    next: Option<Box<OwnedNode>>,
}

fn boxed_list() {
    let first = OwnedNode {
        value: 1,
        next: Some(Box::new(OwnedNode {
            value: 2,
            next: None,
        })),
    };
    let mut current = Some(&first);

    print!("Box (owned next node):");
    while let Some(node) = current {
        print!(" {}", node.value);
        current = node.next.as_deref();
    }
    println!();
    // Dropping first also drops its Box and the node it owns.
}

fn main() {
    raw_pointer_list();
    boxed_list();
}
