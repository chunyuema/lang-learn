use std::cell::RefCell;
use std::rc::Rc;

struct Pool {
    available: Vec<i32>,
}

impl Drop for Pool {
    fn drop(&mut self) {
        println!("  Destroying pool; pool size: {}", self.available.len());
    }
}

struct SharedHandle {
    pool: Rc<RefCell<Pool>>,
}

impl Drop for SharedHandle {
    fn drop(&mut self) {
        println!("  Destroying shared handle; returning 42");
        println!("  Pool owners: {}", Rc::strong_count(&self.pool));
        let mut pool = self.pool.borrow_mut();
        pool.available.push(42);
        println!("  Pool size: {}", pool.available.len());
    }
}

struct Service {
    pool: Rc<RefCell<Pool>>, // Rust drops this field first.
    handle: SharedHandle,    // The handle still owns the pool when it drops.
}

fn main() {
    println!("Shared pool: the handle keeps the pool alive");
    {
        let pool = Rc::new(RefCell::new(Pool {
            available: vec![1, 2],
        }));
        let service = Service {
            pool: Rc::clone(&pool),
            handle: SharedHandle {
                pool: Rc::clone(&pool),
            },
        };
        drop(pool); // Leave only the service's two owners.
        println!("  Pool owners: {}", Rc::strong_count(&service.pool));
        println!(
            "  Both pointers share the pool: {}",
            Rc::ptr_eq(&service.pool, &service.handle.pool)
        );
    } // service.pool drops first, then service.handle returns 42.
}
